# MiniMax H3: speech references, local rendering, and the next six months

Research date: **2026-11-18**, America/Los_Angeles. Host receipts taken
November 19 UTC belong to November 18 locally. Prices are USD estimates before
tax and creative retries, not account quotes.

## Decision and work completed

**Use fal's H3 Max Lip Sync for a small, audio-driven mouth-reference test.**
Its purpose here is matching visible mouth movements to the existing speech,
not replacing the voices. The user's conversation with fal engineering is
recorded as a recommendation for this specialized model, not as a measured
win on our illustrated cat. We have not verified downloadable weights for
that exact fal model.

Start with the existing cat line: **6.375 seconds, $0.51 at 768p per attempt**.
If it works, a twelve-clip library of five-second attempts costs **$4.80**.
Extract and register usable jaw animation for the local compositor. The
accepted MOSS appearance adapter, walking poses, scenery and soundtrack remain
the baseline against which the candidate is judged.

Completed in this session:

- Read-only hardware/runtime checks on **eureka and ord**, saved in
  host-preflight.json.
- Prepared the actual cat reference image, dry voice, exact canonical-audio
  excerpt, transcript, hashes and fal request template locally.
- Added an optional mouth-reference input to the current v7 renderer and an
  isolated canary command that loads the frozen full-episode dependencies.
- Tested jaw isolation, unchanged alpha, speaker gating, checksums and prices;
  compared the unchanged candidate renderer against the frozen production
  renderer and checked decoded PCM identity. Detailed receipts are below.

**Not completed:** H3 inference, a fal submission, automatic mouth extraction,
an accepted replacement mouth performance, or H3/duotone LoRA training.
Provider spend is **$0**. U.S. users can apply for a separate license to run
the downloadable MiniMax H3 Base weights. Izzi has yet to obtain that license
or validate a working configuration on either host.

The current film is [Here Lies Trouble, complete local MOSS render,
52:35.375](https://situationshipin.space/review/here-lies-trouble-local-full-20261117/).
The [November 17 fal report](20261117.fal.ai_stage_4.md) contains the broader
provider, image/video, voice and funding comparisons.

## Which H3 product does what?

| Product | Input and role | Availability relevant to Izzi |
| --- | --- | --- |
| **fal H3 Max Lip Sync** | A still image plus supplied speech; specialized mouth synchronization | Hosted endpoint `minimax/h3-max/lip-sync/image-to-video`; no verified public weights for this exact service |
| **fal H3 Max general video** | Prompt, image or multimodal references; fal post-training of H3 | Separate endpoints. A dialogue-generating I2V call is not the same as following our recorded speech |
| **MiniMax H3 Base Ref2VA** | Image/video/audio references plus text; jointly generates video and audio | Public weights; local audio-reference candidate, with no demonstrated equivalence to fal Lip Sync |
| **MiniMax H3 Base FL2VA** | Text and optional first/last images | Public weights, but the wrong starting workflow for supplied-audio mouth matching |
| **MiniMax H3-Image** | Still generation and image editing | Released **2026-11-11**; potentially useful for anchors, not speech animation |
| **Pika H3 Flex** | H3-derived FL2VA/Ref2VA acceleration adapters | Public six-step adapters; a separate derivative, not fal's lips weights |

fal describes its own post-training in [Introducing H3 Max](https://blog.fal.ai/introducing-h3-max-by-fal/).
The [public H3 model card](https://huggingface.co/MiniMaxAI/MiniMax-H3) and
[Pika model card](https://huggingface.co/Pika-Labs/Pika-H3-Flex) identify their
separate checkpoints and adapters. Pika's six-step schedule reduces denoising
work; it does not eliminate the large base and conditioning models or change
the inherited license. Its published H100 results are not timings for eureka.

### The hosted speech endpoint

The current [API schema](https://fal.ai/models/minimax/h3-max/lip-sync/image-to-video/api)
accepts `image_url`, `audio_url`, resolution, optional transcription guidance
and seed. It lists **5 seconds to 15 minutes** of audio and image aspect ratios
from **0.4 to 2.5**. It does not expose an input video, mask, canonical transcript,
viseme track or text motion prompt. Treat returned dimensions, frame rate and
duration as metadata to inspect before conforming to the local 24 fps timeline.

The older [September landing page](https://fal.ai/h3-max-lip-sync) describes a
15-second limit; that conflicts with the current API. Use the endpoint schema
and current pricing, and keep this first test below 15 seconds anyway. The
generic “Prompt” panel on the model page is not evidence of a supported prompt
field in this lip-sync request.

Illustrated-image support is encouraging, but the cat's small sideways muzzle
is a harder case than a human presenter. The dog and unicorn also need separate
tests; a bird's beak cannot inherit a human viseme judgment automatically.

## fal cost for reference animation

The [endpoint price](https://fal.ai/models/minimax/h3-max/lip-sync/image-to-video)
is per generated second. **Requests longer than 15 seconds cost 1.2 times the
rate for the whole request**, not only the excess. The reusable-reference
scenarios below keep each request between 5 and 15 seconds.

| Output tier | USD/second | 5 seconds | 10 seconds | 15 seconds | 30 seconds, including multiplier |
| --- | ---: | ---: | ---: | ---: | ---: |
| 480p | $0.05 | $0.25 | $0.50 | $0.75 | $1.80 |
| 768p | $0.08 | $0.40 | $0.80 | $1.20 | $2.88 |
| 1080p | $0.16 | $0.80 | $1.60 | $2.40 | $5.76 |
| 2K | $0.32 | $1.60 | $3.20 | $4.80 | $11.52 |

For independent requests, calculate
`sum(duration_seconds × resolution_rate × (1.2 if duration > 15 else 1))`.
Each successful attempt counts, including a clip rejected for artistic reasons.
According to [fal's billing documentation](https://fal.ai/docs/documentation/model-apis/pricing),
queue time and server errors at HTTP 500 or above are not billed. Re-query
`GET https://api.fal.ai/v1/models/pricing?endpoint_id=minimax/h3-max/lip-sync/image-to-video`
with the account key before submitting; preserve the rate/estimate response and
reconcile the resulting usage line items. No account-specific quote was fetched.

### Acquisition budgets

| Proposed experiment | Generated seconds, including attempts | 480p | 768p | 1080p | 2K |
| --- | ---: | ---: | ---: | ---: | ---: |
| Actual prepared cat turn, one take | 6.375 | $0.32 | **$0.51** | $1.02 | $2.04 |
| Six five-second cat excerpts, two takes each | 60 | $3.00 | **$4.80** | $9.60 | $19.20 |
| Six ten-second excerpts, two takes each | 120 | $6.00 | $9.60 | $19.20 | $38.40 |
| Twelve five-second cat excerpts, three takes each | 180 | $9.00 | $14.40 | $28.80 | $57.60 |
| Four characters × twelve five-second excerpts × two takes | 480 | $24.00 | $38.40 | $76.80 | $153.60 |

These are corpus proposals, not proven sample requirements. **Start with two
takes of the prepared line: $1.02 at 768p.** Compare that with one 1080p take at
the same $1.02 cost if the muzzle lacks usable detail. Then spend up to roughly
$5 on varied cat speech. A 25% retry allowance makes the $4.80 plan **$6.00**.
Do not pay for four-character coverage before the cat test succeeds.

The reference is a tight crop, so 768p devotes many more pixels to the mouth
than a complete portrait film frame would. The current neutral lip is only
about 12 source pixels wide; upscaling it does not recover missing detail.
Judge whether higher provider resolution improves the registered jaw, rather
than buying 2K simply because the final film is 1080 × 1920.

There is no new TTS or image-generation charge in these budgets: both inputs
already exist. Registration, selection, local rendering, storage, electricity,
training and human review are additional work, not part of the API price.

### Cost of matching every existing line

Measured from the frozen `episode-v1/inputs/full-timeline.json`:

| Scope | Turns | Speech span, excluding inter-turn gaps | Calls after splitting at ≤15 s | Billed seconds after padding sub-5 s turns | 768p, one take | 1080p, one take |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Cat only | 44 | **493.325 s** | 57 | **511.625 s** | **$40.93** | **$81.86** |
| All four speakers | 191 | 3,093.075 s | 303 | 3,156.850 s | **$252.55** | **$505.10** |

Method: for each turn of duration `d`, use `ceil(d / 15)` balanced requests and
bill `max(d, 5)` seconds in total. For turns at least five seconds long, balanced
splits avoid an undersized last request. Short turns receive silence, not audio
from a neighboring speaker. These are duration-based lower planning estimates;
actual cuts should follow utterances and may add handles or overlap. Two takes
double the figures. Whole-film cloud generation and the reusable library are
different purchases; a 60-second atlas does not automatically supply exact
timing for all 493 seconds of cat speech.

## Local H3 on eureka and ord

### Measured hardware, not the older October disk inventory

Both hosts report Ryzen AI MAX+ 395 / Radeon 8060S and 32 logical CPUs.
The table records the November 18 hardware observations and bounded runtime
search. Host preflight receipt
· [November 20 ord verification](#ord-verification-on-2026-11-20)

| Observation | eureka | ord |
| --- | --- | --- |
| Host-visible RAM | 31.11 GiB; 27.36 GiB available | 125.07 GiB; 120.07 GiB available |
| Dedicated GPU allocation | **96 GiB**; ROCm reported about 95.85 GiB free | **0.5 GiB** dedicated; sysfs GTT limit about **62.54 GiB** |
| Free home filesystem | **423.12 GiB** | **1,101.05 GiB** |
| Working ML environment found | `/home/bkoz/qwen-image/.venv`, plus Higgs audio | None in the limited matching-venv search; not proof none exists elsewhere |
| Runtime | PyTorch 2.12 ROCm 7.13 build, Diffusers 0.39.0, Transformers 5.15.0; BF16 reported supported; TorchAO absent | No H3-capable HIP runtime verified |

These are two configurations of shared physical memory. Do not add the host
and GPU figures as independent pools, treat ord's entire RAM as allocatable
VRAM, or assume its small dedicated allocation means only 512 MiB can ever be
used by the GPU. The GTT figure is also not a successful HIP allocation test.

### Install the prerequisites on ord

Run on `ord` (Fedora 44, Radeon 8060S / `gfx1151`). Install the Fedora
packages and check that `rocminfo` lists the `gfx1151` agent under your login.

```bash
sudo dnf install python3 python3-pip rocminfo numactl-libs
rocminfo
```

Create a dedicated Python 3.14 virtual environment. Use the PyTorch 2.12
prerelease build recorded on eureka and the matching torchvision wheel from
AMD's legacy index. Diffusers 0.40.0 ships the H3 modular pipeline. Use
TorchAO 0.18.0 for its int8 weight-only configuration.
[AMD gfx1151 PyTorch wheels](https://rocm.nightlies.amd.com/v2/gfx1151/torch/)
· [Diffusers 0.40.0 release notes](https://github.com/huggingface/diffusers/releases/tag/v0.40.0)
· [TorchAO 0.18.0 release notes](https://github.com/pytorch/ao/releases/tag/v0.18.0)

```bash
izzi_h3_venv="$HOME/.venvs/izzi-h3"
python3.14 -m venv "$izzi_h3_venv"
izzi_h3_python="$izzi_h3_venv/bin/python"

torch_build='2.12.0a0+rocm7.13.0a20260411'
"$izzi_h3_python" -m pip install --index-url https://rocm.nightlies.amd.com/v2/gfx1151/ \
  "torch==$torch_build" 'torchvision==0.27.0a0+rocm7.13.0a20260411'
"$izzi_h3_python" -m pip install --index-url https://pypi.org/simple \
  "torch==$torch_build" 'diffusers==0.40.0' 'transformers==5.15.0' 'torchao==0.18.0' \
  accelerate safetensors einops av soundfile
"$izzi_h3_python" -m pip check
```

The eureka receipt records BF16 as supported. Check the H3 and Qwen3-VL
imports, HIP device, and one BF16 and int8 weight-only forward pass on ord
before loading checkpoints. PyTorch exposes HIP devices through `torch.cuda`.

```bash
"$izzi_h3_python" - <<'PYTHON'
from importlib.metadata import version

import torch
from diffusers.modular_pipelines.minimax_h3 import MiniMaxH3Blocks
from torchao.quantization import Int8WeightOnlyConfig, quantize_
from transformers import Qwen3VLForConditionalGeneration

for package in ("torch", "torchvision", "diffusers", "transformers", "torchao"):
    print(package, version(package))

assert torch.version.hip and torch.version.hip.startswith("7.13"), "Expected ROCm 7.13"
assert torch.cuda.is_available(), "HIP GPU unavailable"
device = torch.cuda.get_device_properties(0)
print("HIP", torch.version.hip, device.name, device.gcnArchName)
assert device.gcnArchName.split(":")[0] == "gfx1151", "Expected Radeon 8060S"

bf16_supported = torch.cuda.is_bf16_supported()
print("BF16 reported supported", bf16_supported)
assert bf16_supported, "BF16 unavailable"
print("H3 imports", MiniMaxH3Blocks.__name__, Qwen3VLForConditionalGeneration.__name__)

sample = torch.ones((1, 128), device="cuda", dtype=torch.bfloat16)
layer = torch.nn.Linear(128, 128, bias=False, device=sample.device, dtype=sample.dtype)
layer.eval().requires_grad_(False)
with torch.no_grad():
    layer.weight.fill_(0.125)
    expected = torch.full_like(sample, 16.0)
    torch.testing.assert_close(layer(sample), expected)
    quantize_(layer, Int8WeightOnlyConfig(version=2))
    assert layer.weight.qdata.dtype == torch.int8, "Expected int8 weights"
    torch.testing.assert_close(layer(sample), expected, rtol=0.02, atol=0.02)
torch.cuda.synchronize()
print("BF16 and TorchAO int8 weight-only smoke tests passed")
PYTHON
```

#### Ord verification on 2026-11-20

The Python 3.14 venv at `/home/bkoz/.venvs/izzi-h3` passed `pip check` with
PyTorch `2.12.0a0+rocm7.13.0a20260411`, torchvision
`0.27.0a0+rocm7.13.0a20260411`, Diffusers `0.40.0`, Transformers `5.15.0`,
and TorchAO `0.18.0`.

- PyTorch detected the Radeon 8060S (`gfx1151`) through HIP `7.13.60980`
  and reported BF16 support. The BF16 and TorchAO int8 weight-only forward
  checks passed on the GPU. The quantized layer held `torch.int8` weights.
- `MiniMaxH3Blocks` and `Qwen3VLForConditionalGeneration` imported.
  Diffusers and Transformers both initialized their `TorchAoConfig`
  with `Int8WeightOnlyConfig(version=2)`.
- TorchAO emitted load warnings for its CUTLASS and MXFP8 extensions.
  Imports also warned that loading checkpoints serialized with TorchAO
  may be affected.

H3 checkpoint loading, peak memory, and inference on ord remain untested.

### Checkpoint size and feasible execution strategy

The public checkpoint indexes were read without downloading tensor shards:

| Component | Declared tensor bytes | GiB |
| --- | ---: | ---: |
| Ref2VA transformer | 66,280,430,080 | 61.728 |
| Conditioning encoder | 66,714,780,128 | 62.133 |
| **Subtotal** | **132,995,210,208** | **123.861** |

Sources: [transformer index](https://huggingface.co/MiniMaxAI/MiniMax-H3/blob/main/transformer_ref/diffusion_pytorch_model.safetensors.index.json)
and [encoder index](https://huggingface.co/MiniMaxAI/MiniMax-H3/blob/main/text_encoder/model.safetensors.index.json).
This excludes VAEs, activations, caches and loading workspace. Some documentation
labels approximately 61.7 and 62.1 “GB”; the actual byte counts above are **GiB**.
Loading both task transformers would waste another approximately 61.7 GiB.

**Neither host has room for the complete ordinary BF16 pipeline resident at
once.** Eureka is the better existing GPU runtime, while ord has more room for
host-side staging. The standard CPU-offload recipe is not an automatic solution
on eureka: moving a 62 GiB component into 31 GiB of visible host RAM is itself a
problem. Disk capacity is now sufficient; it is not the old October bottleneck.

The [Diffusers H3 guide](https://huggingface.co/docs/diffusers/v0.40.0/en/api/pipelines/minimax_h3)
uses `ModularPipeline`, with `workflow="ref2va"` selecting the needed partition.
It documents int8 loading and offloading, including a roughly 75 GB host-memory
recipe. Quantization reduces the large tensors but still needs load-time
workspace. Its CUDA examples do not establish TorchAO kernel support on this
ROCm/gfx1151 system. Use a separate environment and compatible PyTorch attention;
do not insert Hopper-only FlashAttention settings into the working Qwen runtime.

For a future authorized local test, follow the smoke test with sequential
component loading and peak host/GPU memory measurements, then one short
Ref2VA request. A 544 × 960 draft and 124 frames at 24 fps are an initial
engineering probe, not the final film resolution. The Diffusers frame count
uses a `17n + 5` lattice; pad and trim against the sample/frame manifest rather
than assuming a request for 120 frames returns exactly five seconds.

MiniMax's [architecture note](https://www.minimax.io/news/minimax-h3-open-source)
also describes precomputable AdaLN branches, potentially avoiding about 13B
parameters during inference. That is an optimization to verify in the chosen
implementation, not memory savings already measured here. Sequentially caching
conditioning on ord and denoising on eureka is another possible engineering
experiment; it needs a versioned embedding interface. The hosts are not two
devices in one ordinary `device_map`, and their network does not make a
transparent pooled GPU.

Public base output is 768p-class, 24 fps with generated 32 kHz stereo audio.
The full official system additionally uses hosted context processing and 2K
regeneration. A supplied audio reference conditions the base; it is not proof
that generated speech preserves the recording sample for sample. Even after
remuxing the canonical audio, visibly mistimed mouths remain mistimed.

### U.S. access to the MiniMax H3 Base weights

The standard community license excludes the **U.S., EU, UK and Republic of
Korea**. It also restricts using the model or its outputs to improve other AI
models, except H3 or its derivatives. [H3 community license](https://huggingface.co/MiniMaxAI/MiniMax-H3/blob/main/LICENSE)

**U.S. applicants can get licensed access to the downloadable H3 Base
weights through MiniMax's territorial exception.** Applicants agree to the
license terms and commit to safeguards in the request form. MiniMax reviews
the proposed deployment before granting authorization. [License request form](https://platform.minimax.io/h3-license)
· [MiniMax license Q&A](https://huggingface.co/MiniMaxAI/MiniMax-H3/blob/main/docs/QA-about-License.md)

Izzi has yet to obtain a U.S. license. The session ended before any H3 weights
were downloaded or run on eureka or ord.

The current [H3-Image license](https://huggingface.co/MiniMaxAI/MiniMax-H3-Image/blob/main/LICENSE)
contains similar territory and other-model-training restrictions. It is not
an uncomplicated source of training images for the local MOSS model.

For fal output, distinguish **saved animation assets replayed by a compositor**
from **training or distilling another AI model**. fal's [terms, section 14](https://fal.ai/legal/terms-of-service)
also restrict competing uses of third-party materials and outputs, and allow
additional provider terms. The model-specific terms need to support the intended
use before treating H3 clips as a MOSS training dataset. This report prices
reference acquisition; it does not claim that output ownership grants every
downstream training right. No provider was contacted on the user's behalf.

## Cat speech experiment and integration with the current renderer

### Prepared input

`outputs/here-lies-trouble/lipsync-20261118/cat-turn-004/` contains:

- `cat-reference.png`: an enlarged crop from the accepted attached walking
  head, phase zero; source crop `[240, 18, 340, 118]`.
- `voice-dry.wav`: original Kokoro speech at 24 kHz mono / 24 bit, frames
  **991–1143** of the episode clock, corresponding to **41.291667–47.666667 s**.
- `canonical.wav`: exactly the matching 48 kHz stereo / 24 bit delivery PCM.
- `reference.json`: source hashes, exact interval, transcript, pricing and
  production identity; `fal-input.template.json`: ready-to-fill hosted URLs.

Turn 4 says: “But like I said before, Filipino performers deserve so much
better. They deserve a lot more.” Its 6.1 seconds of speech has short silence
handles; the submitted clip would be **153 frames / 6.375 seconds**. The request
would use `768P`, transcription enabled, seed `2026111801`. The transcript is
retained for review; the API does not accept it as a supplied transcript field.

The complete production identity is
`c8a891c7b0afc5d9263f913f23a0df9ca3c0203a39f4e310cb0daac7a1e3f9df`.
The canonical WAV SHA-256 is
`efc0ad9a7bdf1bd39a47003db860c4efc9d6659b912e6c32d22f66aa1d000cec`.
The tracked reference receipt
contains the remaining asset hashes.

### How a generated reference becomes useful locally

1. Submit only the selected head and dry voice after the acquisition decision.
   Save request ID, resolved input URLs, parameters, rate quote and response.
2. Download the original result immediately. Inspect actual geometry, rate,
   timing, extra motion and speech fidelity. Keep the original even if rejected.
3. Stabilize the head against eyes/nose landmarks. Reject identity changes,
   invented human lips/teeth, excessive head movement and failed muzzle tracking.
   Automatic human face landmarks are not assumed reliable on this cat.
4. Register each usable mouth crop into the neutral jaw rectangle. Save RGBA
   patches, transforms, source frame numbers and hashes on the episode's 24 fps
   clock. This registration step is **not implemented by the canary command**.
5. Apply the saved jaw patch before the existing animal is composited into the
   scene. Keep its walking phase, alpha, eye, head silhouette and foreground
   occlusion. Restore exact canonical audio in the review output.
6. Review full-frame and enlarged-mouth A/B clips. Only an accepted track should
   become a new production recipe; never overwrite the November 1 master.

The current scalar mouth control follows audio energy. It supplies rhythm but
cannot distinguish closed /m,b,p/ from wide vowels or rounded /o,u/. A useful
reference should improve those distinctions. Measure closure/onset timing to
within **two 24 fps frames (83 ms)** as an initial review target, not a claimed
model guarantee. Include silence, fast consonants, sustained vowels and longer
phrases; inspect drift at both ends. Compare identical audio and source art.

A reusable library needs a separate mapping from new speech to mouth states:
phoneme alignment, reviewed species-specific visemes and coarticulation. Reusing
one generated jaw loop under every sentence would not provide lip sync. Human
lip-sync scores alone are weak evidence on a nonhuman muzzle; direct review
and frame-level timing remain necessary.

### Implemented local interface and reproducibility

- v7 renderer: optional
  `speech_surface` callback; omitted or mouth-ablated calls retain the old path.
- MouthTrack adapter: cat-only 24 fps
  track, canonical-audio hash, per-patch checksum and explicit provenance.
  It changes RGB only inside the existing tracked jaw rectangle and preserves
  alpha exactly. Other actors, other speaking turns and time outside the track
  use the old behavior. RMS does not suppress a supplied speech closure.
- Canary CLI: `prepare` and `render`;
  no network submission, download or automatic production promotion. A render
  is bounded to 15 seconds and writes to a new directory outside the frozen run.
- Contract tests: checksum,
  speaker/time gating, patch containment, alpha identity and billing boundary.

The compiled production implementation calls v7 `hlt_local_stage5_art.py`,
whereas the same filename directly under `scripts/` is an older renderer. The
canary deliberately loads the frozen `implementation-v1` dependencies, then
the updated top-of-tree v7 renderer with the full-route background. This avoids
silently testing the wrong walking/head implementation.

The validation receipt
records **five passing contract tests**, exact baseline pixels across **153
frames**, and exact canonical PCM. An **18-frame synthetic magenta jaw patch**
exercised all walking phases: 8,176 pixel changes across those frames were
confined to the cat's jaw, with every pixel outside it unchanged. All **563
frozen production inputs** passed their stored hashes. This proves the
integration boundary, not speech quality. The synthetic clip is not an H3
sample and has not been published as a production proof.

Run from the repository root; use a fresh output directory for each attempt:

```bash
python3 -B scripts/check-hlt-local-lipsync.py
python3 -B scripts/hlt-local-lipsync.py prepare --turn 4 \
  --output outputs/here-lies-trouble/lipsync-20261118/cat-turn-004-repeat
python3 -B scripts/hlt-local-lipsync.py render \
  --start-frame 991 --frames 153 \
  --output outputs/here-lies-trouble/lipsync-20261118/baseline-repeat
# After registration creates a real mouth track:
python3 -B scripts/hlt-local-lipsync.py render \
  --track path/to/track.json --start-frame 991 --frames 153 \
  --output outputs/here-lies-trouble/lipsync-20261118/candidate-repeat
```

Track schema `izzi.local-lipsync-mouth-track/1` contains `actor: "cat"`,
`fps: 24`, `start_frame`, the full `canonical_audio_sha256`, `provenance`,
and an ordered `frames` list of `{ "patch": "frames/000000.png", "sha256": "…" }`.
Each RGBA patch is already registered to the neutral jaw crop and is resized
to the tracked per-phase jaw box. Provenance is `fal-h3-max-lip-sync`,
`local-minimax-h3`, or explicitly `synthetic-test`; store provider request/model
revision and source video hash there. The adapter does not infer approval from
provenance, and the CLI never promotes a track.

Archive raw references, registration data, candidate MKV and receipts together
under a content-hashed off-disk object prefix. Keep small manifests and code in
Git, not just temporary fal URLs. Until such an upload is verified, the media
remain local-only. A GitHub issue can link the baseline, A/B proof, budget and
accept/reject decision; do not make a changed README the only approval record.

## duotone-111: local H3 LoRA and open-weight alternatives

The November 18 review found three local Stage 3 style frames awaiting
human review.

The Stage 3 specification
and prompt manifest
require monochrome adult 2D cinematic animation, broad grayscale cel shadows,
1940s noir depth, hidden fictional faces and patterns appearing as physical
light, smoke, mesh or reflection. They reject photographic rendering, etched
hatching, poster flattening and added people/props. The inspected telephone
frame has a hidden face and a distant silhouette; this is primarily an
**appearance, atmosphere and motion** experiment, not a visible-mouth test.

The seed-image packs separate grounded noir from Tokyo psychedelia. Their
anchor/support/reject selections are still unfilled. Three related images are
not an adequate demonstrated training corpus. First curate those packs and
keep the two visual worlds distinct; apply their transition grammar deliberately.

| Route | What it could teach or test | Recommendation for these hosts |
| --- | --- | --- |
| H3 Base + project-specific H3 LoRA | Style/identity and, with paired clips, selected temporal behavior | Technically plausible, but not presently runnable under the established local license/runtime conditions |
| H3 + Pika Flex acceleration + project LoRA | Faster sampling with a separate style adapter | Test adapter interaction and exact schedule; do not assume composability, speech gains or less training memory |
| Existing local image workflow + deterministic 2.5D motion | Held compositions, parallax, smoke, rain and restrained character motion | Lowest implementation risk; preserves the curated noir frame while a video model is evaluated |
| **Wan2.2 TI2V 5B** local baseline | Open-weight 720p/24 fps image-to-video, with the established audio added locally | More practical first open-weight moving-shot comparison; validate ROCm inference before selecting a trainer |

The [official H3 integration directory](https://github.com/MiniMax-AI/awesome-minimax-h3-integration)
explicitly distinguishes public inference from community training tools. Its
supervised-trainer example reports multi-A800 training, while RL recipes use
multi-GPU configurations. A small LoRA file does not make base-model activations
and optimizer work small. We have no measured H3 LoRA training capacity on
either APU. Training a still-image adapter is also not equivalent to training
temporal performance.

[Wan2.2 TI2V 5B](https://huggingface.co/Wan-AI/Wan2.2-TI2V-5B) provides an
Apache-2.0 model with a documented consumer-GPU inference path. Its repository
is about 34.2 GB including transformer, encoder and VAE. This is a feasibility
baseline, not a claim it is November's best model or an audio-driven lips
replacement. CUDA success on a 4090 does not certify AMD support. A trainer
example for Wan's 14B MoE must not be passed off as a tested 5B video-LoRA recipe.

Proposed duotone experiment:

1. Select and approve the telephone, stair-threshold and mesh-speakeasy anchors.
   Generate one five-second local I2V take per scene before training anything.
   Telephone: breath, thin smoke and a small hand adjustment; staircase: one
   restrained step; speakeasy: moving shadow/reflection. Keep identities hidden.
2. Score grayscale palette, cel-shadow edges, composition, pattern stability,
   identity concealment and coherent motion. Use the same anchor and motion
   brief across models; preserve failed takes.
3. If the base repeatedly loses the style, propose **24–48 curated stills**
   for an appearance pilot. If motion remains the problem, separately propose
   **12–24 distinct five-second clips** with captions. These are starting
   experiment sizes, not evidence that they suffice for H3 training.
4. Hold out an entire scene/source family. Do not put adjacent frames from one
   generated shot in both training and validation. Compare base, adapter and
   deterministic animation against the held-out scene.
5. Establish an actual trainer, memory peak, fixed step budget and compatible
   checkpoint before committing to a film-wide LoRA. For an H3 pilot, confirm
   that the U.S. license covers the planned fine-tuning and output use.

### Duotone-111 pilot and opening cut on 2026-11-20

#### Opening review

Rendered the first **5.0 minutes** of `20260820_dutotone_111_first.wav` as
a **33-shot portrait animatic** at 432 × 768 and 24 fps. A locally generated
Qwen-Image-Edit-2511 café plate carries the dialogue with animated steam,
light and reframing. The cut uses the deterministic mesh and stair takes
for the noir world and escape beats, then a monochrome grade of the Wan
telephone take during the weekly-call exchange. Human review is pending.
Captioned MP4
· Frame preview

Both exports contain **7,200 frames over 300.0 seconds**. The MKV preserves
all **13,230,000 stereo sample frames** of the source excerpt as 44.1 kHz,
16-bit PCM. Decoded audio matched the source sample for sample. The MP4 uses
AAC and burns in 99 draft ASR caption cues, subdivided within the original
phrase timestamps. PCM master
· Caption file
· Shot plan
· Render receipt

#### Matched motion canaries

The telephone, stair-threshold and mesh-speakeasy Stage 3 frames served
as provisional anchors. Each scene has one deterministic take rendered
on ord and one Wan2.2 TI2V 5B take. The six silent drafts use 288 × 512
portrait frames at 24 fps for 5.0 seconds each.
Side-by-side playback
· Anchor hashes and settings

Both workers verified the 21 checkpoint files for Wan2.2-TI2V-5B-Diffusers
revision `b8fff7315c768468a5333511427288870b2e9635`. Wan ran 16 steps at
guidance 5.0 with Diffusers 0.40.0 and PyTorch 2.12 on ROCm 7.13. Each
take encoded the first 120 of 121 generated frames. The initial FP32
decoder was stopped during the smoke test. The successful runs used an
untiled BF16 VAE with MIOpen FAST. Checkpoint manifest
· Smoke-test and render logs

| Wan take | Host | Inference seconds | Peak GPU allocation (GiB) | Finding in the sampled frames |
| --- | --- | --- | --- | --- |
| Telephone | eureka | 116.789 | 23.343 | Smoke and small hand motion, with faint color bands and shifting table reflections |
| Stair threshold | ord | 125.428 | 23.342 | Colored glare and softened silhouette obscure the step |
| Mesh speakeasy | eureka | 115.777 | 23.345 | Saturated bands, competing background shapes and unstable mesh |

Inference timings include VAE decoding. The deterministic takes preserved
the staging and physical patterns with subtle motion. The stair and mesh
drift motivates an appearance pilot with 24–48 independently curated noir
stills. Keep the mesh-speakeasy source family together as a holdout and keep
the Tokyo pack separate. Trainer validation and approved training assets
are pending. Local H3 LoRA also requires verified U.S. authorization.
Scores and curation proposal
· [Wan 5B trainer candidate](https://github.com/modelscope/DiffSynth-Studio/blob/main/examples/wanvideo/model_training/lora/Wan2.2-TI2V-5B.sh)

## MiniMax outlook: 2026-11-18 through 2027-05-18

**No dated announcement for the next MiniMax video model was found.** Do not
budget against an assumed H3.1/H4 date. The newest verified media release is
**H3-Image, announced November 11**, which is already available rather than a
future video replacement. Its [release announcement](https://www.minimax.io/blog/minimax-h3-image)
describes still generation/editing, up to 16 references and 4096 × 4096 output;
its sub-ten-second claim is vendor performance, not a local APU measurement.

| Product area | Confirmed current state | Expectation within the six-month window | Izzi consequence |
| --- | --- | --- | --- |
| H3 video successor | H3 launched July 31; weights announced August 3 | **No confirmed successor name or ship date.** Further capability/performance work is plausible, not a dated roadmap | Continue current canaries; rerun them when an actual checkpoint/API ships |
| H3 open implementation | August release promised later sparse attention and eventual 2K-regeneration code | Published intent, **undated**; no verified delivery commitment for this window | Track releases and licenses; do not count hosted features as local today |
| H3-Image | November 11 open-weight/API release | Further image edits and serving optimization are a planning inference; no announced next image release date | Useful anchor comparison now, subject to its separate license; not a lip-sync replacement |
| Speech | [Speech 2.8](https://www.minimax.io/news/minimax-speech-28), January 23; cloning, sound tags and multilingual work | The post signals more language work, without a six-month schedule or confirmed next model name | Optional voice auditions; do not recast the locked HLT soundtrack during a mouth test |
| Music | [Music 3.0](https://www.minimax.io/blog/minimax-music-3-0-next-generation-open-weights-production-ready-versatile-music-model), August 13; open-weight song generation | No confirmed next music-model release date found | Potential future duotone score experiment, separate from dialogue sync |
| Language models and agent products | [M3.1 Flash](https://www.minimax.io/blog/minimax-m31f), October 19; Code Mini Apps listed October 22 in the [release index](https://ir.minimax.io/news-events/new-releases) | Continued agent/tool improvements are plausible; no dated next foundation-model commitment found | Planning, metadata and code assistance, not direct mouth rendering |
| fal H3 Max / Lip Sync | fal's specialized post-training and hosted endpoints | Updates may come independently of MiniMax's base releases; **no verified public-weight release promise** | Pin endpoint/settings and preserve outputs; reassess quality when the service changes |

This is a dated watchlist, not a prediction that all seven rows ship a new
product. Suggested checks: recheck release notes at the next paid test, review
local viability in January 2027, and reassess the architecture by May 18.
No recurring automation was created. Buying a small reference library now
does not require waiting for an unannounced model or retraining after every
vendor release.

### Studio agreements and the development outlook

The user raised studio settlements as a reason to expect continued investment
in both platforms. The verified ByteDance event is the **2026-08-17 MPA MOU**,
covering IP safeguards around Seedance and Seedream. Both the
[MPA](https://www.motionpictures.org/advocacy/fostering-responsible-innovation/)
and [ByteDance/TikTok announcement](https://newsroom.tiktok.com/mpa-and-bytedance-announce-global-agreement-to-protect-intellectual-property-on-ai-video-and-image-generation-models?lang=en)
describe that framework. It is evidence of engagement and safeguards, not a
published blanket studio-content license, local-weight grant or model schedule.

**A corresponding MiniMax studio settlement was not verified.** The retrieved
[May 22 court order](https://www.loeb.com/-/media/files/pdfs/2026-pdf/cases-of-interest-pdfs/disney-v-minimax.pdf)
denied motions to dismiss in Disney/Universal/Warner's case. A
[November 18 secondary docket review](https://datapacts.com/cases/disney-minimax/)
reports no settlement in the entries it read through October 20. That limited
record cannot rule out later or private agreements; it also cannot substantiate
the claim that both disputes are settled.

Continued development is supported directly by the shipped H3, H3-Image and
fal post-training work. Studio engagement may encourage adoption and stronger
controls; that is an inference, not a quantified investment forecast. For Izzi,
the concrete benefits to watch are controllable supplied-audio animation,
repeatable characters, stable APIs, clear output-use terms, and genuinely
deployable local checkpoints—not an assumed settlement-driven release date.
