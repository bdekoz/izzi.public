#!/usr/bin/env python3
"""Run Codex in the current directory on Rizal with DeepSeek V4.1 Flash on Ord."""

import argparse
from contextlib import contextmanager
import json
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import sys
import tempfile
import time
import tomllib
from urllib.request import ProxyHandler, build_opener


CONFIG = Path.home() / ".codex/config.toml.deepseek-v4.1-ord"
MODEL = "ds41-1017-ud-iq2-xxs"
ADDRESS = "127.0.0.1:18081"
BASE = f"http://{ADDRESS}"
SSH = ["ssh", "-T", "-o", "BatchMode=yes", "-o", "ConnectTimeout=10"]
START = "~/models/deepseek-v41-flash-1017/start.sh"
STOP = "systemctl --user stop ds41-1017.service"


def prepare_home(home):
    """Only the dedicated local profile belongs in this temporary Codex home."""
    if not CONFIG.is_file():
        raise RuntimeError(f"Install {CONFIG.name} from beside this script at {CONFIG} first.")
    raw = CONFIG.read_bytes()
    settings = tomllib.loads(raw.decode())
    provider = settings.get("model_providers", {}).get("ord_gufo", {})
    if (settings.get("model") != MODEL or settings.get("model_provider") != "ord_gufo"
            or provider.get("base_url") != BASE + "/v1"
            or provider.get("wire_api") != "responses"
            or provider.get("requires_openai_auth") is not False):
        raise RuntimeError(f"{CONFIG} must select {MODEL} through the Ord loopback provider.")
    context = settings.get("model_context_window")
    compact = settings.get("model_auto_compact_token_limit")
    if not isinstance(context, int) or not isinstance(compact, int) or not 0 < compact < context:
        raise RuntimeError(f"Check the context and compaction limits in {CONFIG}.")
    (home / "config.toml").write_bytes(raw)
    return context


def verify_server(context):
    # Always check the SSH forward directly, even with a system HTTP proxy.
    http = build_opener(ProxyHandler({}))
    with http.open(BASE + "/ready", timeout=5) as response:
        if response.status != 200:
            raise RuntimeError("Gufo is not ready.")
    with http.open(BASE + "/v1/models", timeout=5) as response:
        payload = json.load(response)
    if not isinstance(payload, dict) or not isinstance(payload.get("data"), list):
        raise RuntimeError("Gufo returned an invalid model list.")
    model = next((entry for entry in payload["data"]
                  if isinstance(entry, dict) and entry.get("id") == MODEL), None)
    if model is None:
        raise RuntimeError(f"Ord is not serving {MODEL}.")
    if not isinstance(model.get("context_length"), int) or model["context_length"] < context:
        raise RuntimeError(f"Ord needs at least {context} context tokens for this config. "
                           "Check for other users before restarting the service.")


@contextmanager
def connection(home, context):
    """Own the tunnel for this invocation. The remote service can stay warm."""
    control = home / "ssh.sock"
    ssh = [*SSH, "-S", str(control), "-o", "ControlPersist=no",
           "-o", "ExitOnForwardFailure=yes", "-o", "ServerAliveInterval=15"]
    # Establish the local listener before touching the remote service. A port
    # already in use must never silently route Codex through someone else's API.
    with subprocess.Popen([*ssh, "-M", "-N", "-L", f"{ADDRESS}:{ADDRESS}", "ord"],
                          stdin=subprocess.DEVNULL) as tunnel:
        try:
            deadline = time.monotonic() + 20
            while not control.is_socket():
                if tunnel.poll() is not None or time.monotonic() >= deadline:
                    raise RuntimeError(f"Could not open the SSH tunnel to Ord on {ADDRESS}.")
                time.sleep(0.1)
            subprocess.run([*ssh, "-O", "check", "ord"], check=True, timeout=5,
                           stderr=subprocess.DEVNULL)
            print("Starting or reusing DeepSeek on Ord…", file=sys.stderr)
            subprocess.run([*ssh, "ord", START], check=True, timeout=760,
                           stdin=subprocess.DEVNULL, stdout=sys.stderr)
            if tunnel.poll() is not None:
                raise RuntimeError("The SSH tunnel closed during startup.")
            verify_server(context)
            yield
        finally:
            if tunnel.poll() is None:
                tunnel.terminate()
                try:
                    tunnel.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    tunnel.kill()


def run_codex(home, args):
    env = dict(os.environ, CODEX_HOME=str(home))
    for name in ("CODEX_API_KEY", "OPENAI_API_KEY", "OPENAI_BASE_URL", "DEEPSEEK_API_KEY"):
        env.pop(name, None)
    sandbox = "workspace-write" if args.workspace_write else "read-only"
    flags = ["--strict-config", "--sandbox", sandbox]
    print(f"Codex in {Path.cwd()} · {sandbox} · {MODEL} on Ord", file=sys.stderr)
    if args.check:
        prompt = "Use your shell tool to run exactly pwd. Return only the resulting directory path."
        result = subprocess.run(["codex", "exec", *flags, "--skip-git-repo-check", "--ephemeral",
                                 "--json", prompt], env=env, text=True, stdin=subprocess.DEVNULL,
                                stdout=subprocess.PIPE, check=True, timeout=180)
        events = [json.loads(line) for line in result.stdout.splitlines() if line.strip()]
        items = [event["item"] for event in events if event.get("type") == "item.completed"]
        cwd = str(Path.cwd())
        ran_pwd = any(item.get("type") == "command_execution" and item.get("exit_code") == 0
                      and shlex.split(item.get("command", ""))[-1:] == ["pwd"]
                      and item.get("aggregated_output", "").strip() == cwd for item in items)
        if not ran_pwd or items[-1].get("type") != "agent_message" or items[-1]["text"].strip() != cwd:
            raise RuntimeError("The Codex shell check did not return the current directory.")
        print(f"Verified local shell and model reply: {cwd}")
        return 0
    if args.execute is not None:
        return subprocess.call(["codex", "exec", *flags, "--ephemeral", "--", args.execute], env=env)
    return subprocess.call(["codex", *flags], env=env)


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     epilog="Default: interactive, read-only. Exiting closes the "
                                            "tunnel and leaves Gufo running on Ord.")
    action = parser.add_mutually_exclusive_group()
    action.add_argument("--check", action="store_true", help="verify a read-only Codex pwd round trip")
    action.add_argument("--exec", dest="execute", metavar="PROMPT", help="run a single Codex task")
    action.add_argument("--stop", action="store_true", help="stop the shared model service on Ord and exit")
    parser.add_argument("--workspace-write", action="store_true", help="allow edits in the current workspace")
    args = parser.parse_args()
    if args.workspace_write and (args.check or args.stop):
        parser.error("--workspace-write applies only to interactive sessions and --exec")
    if args.stop:
        return subprocess.call([*SSH, "ord", STOP], stdin=subprocess.DEVNULL)
    if not shutil.which("codex"):
        parser.error("codex must be installed on the client and available on PATH")
    # Codex refuses to create its helper binaries under the system temp directory.
    with tempfile.TemporaryDirectory(prefix=".codex-ord-", dir=Path.home()) as directory:
        home = Path(directory)
        with connection(home, prepare_home(home)):
            return run_codex(home, args)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        sys.exit(130)
    except (OSError, ValueError, RuntimeError, subprocess.SubprocessError) as exc:
        sys.exit(f"codex-ord: {exc}")
