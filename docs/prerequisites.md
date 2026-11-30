# Prerequisites

Back: [izzi](../README.md)

The core toolchain targets Fedora 41 or Alma 9 on multi-core x86_64 hardware.

Some familiarity with Linux, contemporary C++20, and SVG is assumed.

**Text / subtitle / OCR machinery** (used by the time-to-die vertical and the
subtitle capability):

- `tesseract` 5.x — OCR of frames and PDFs into bullet-text and subtitle
  content (already the default OCR engine in the time-to-die draft scripts).
- `ffmpeg` / `ffprobe` with `libass` — probe clip geometry/duration, extract
  frames, and burn SRT/WebVTT subtitles.
- `python3` (stdlib) and `node` — OCR orchestration and subtitle
  serialization helpers.
- Atkinson Hyperlegible fonts installed locally
  (`/home/bkoz/.fonts/atkinson_hyperlegible.2026/`) for legible subtitle and
  label rendering.

## Local MiniMax H3 on ord

- Fedora 44 and Radeon 8060S (`gfx1151`). Install the Fedora packages
  `python3`, `python3-pip`, `rocminfo`, and `numactl-libs`.
- In a Python 3.14 virtual environment, use AMD's gfx1151 wheels for
  PyTorch `2.12.0a0+rocm7.13.0a20260411` and torchvision
  `0.27.0a0+rocm7.13.0a20260411`.
- Install Diffusers `0.40.0` for the H3 modular pipeline, Transformers
  `5.15.0` for Qwen3-VL, and TorchAO `0.18.0` for int8 weight-only
  quantization. Install `accelerate`, `safetensors`, `einops`, `av`, and
  `soundfile` for component loading and media handling.
- Eureka reported BF16 support with this PyTorch build. Verify HIP, BF16,
  and one TorchAO int8 weight-only forward pass on ord before loading weights.

Follow the shell commands and smoke test in
[Install the prerequisites on ord](development/sessions/20261118_model_minimax_h3_explore.md#install-the-prerequisites-on-ord).
