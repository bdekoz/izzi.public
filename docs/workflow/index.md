# Workflows

[Manual](../../index.md)

Updated December 13, 2026. [Run Codex on Rizal with DeepSeek on Ord](#run-codex-on-rizal-with-deepseek-on-ord)
or [compare the local language models](#local-language-models).

[Choose a workflow](../using.md) by input and output. The routes below share the same planning and review stages.

<a id="indexes"></a>

## Choose a workflow

| Group | Scope | Detailed documentation |
| --- | --- | --- |
| General | Shared planning, production stages, review gates and compute roles | [Production loop](#workflow), [stage gates](#stage-gates), [local language models](#local-language-models), [compute resources](#devpac-compute-resources), [November model experiments](#november-model-experiments) |
| Visual | Graphics, motion and video, print and publication | [Visual workflow](visual/index.md) |
| Audio | Speech and voices, recognition and transcript enrichment | [Audio workflow](audio/index.md) |

The [development index](../development/index.md) separates current results from
historical sessions. The [November review](../development/sessions/20261114.documentation_review.md)
records documentation gaps and proposed development work.

## Compute software

### Local language models

Use **DeepSeek V4.1 Flash 1017 on Ord** for the tested Codex workflow.
On December 12, Codex edited a scratch file and ran its test on Rizal while
Ord generated the replies. **MiniMax M3.1 Flash E93 on Eureka** can draft
short prompts and code. Run the tests and check the evidence for each answer.

| Host and model | Tested configuration | What the trial showed |
| --- | --- | --- |
| **Ord · DeepSeek V4.1 Flash 1017** | Gufo 0.41.0 on ROCm, `UD-IQ2_XXS`, 32,768 tokens, 80 GiB expert cache | December 12. All 12 receipt answers matched. All 16 proposed repairs needed leading spaces removed before the tests passed. |
| **Eureka · MiniMax M3.1 Flash E93** | ROCmFPX llama.cpp on Vulkan, `UD-IQ1_M-E93`, 2,048 tokens, `127.0.0.1:18083` | December 4. Three of five structured answers passed. It missed a frame boundary and misclassified a completed job. |
| **Eureka · DeepSeek V4 Flash 0731** | `ds4` on ROCm, 4,096 tokens, `127.0.0.1:18080` | October 21. Structured output and a tool call passed. This older checkpoint fits in GPU memory and remains a fallback while Ord renders video. |
| **Eureka · Ornith 1.5** | Ollama, `ornith-1.5:35b`, `Q4_K_M` | October 21. Median time for a warm request on the short C++ prompt was 2.05 seconds. The 262,144-token limit comes from model metadata. |

**Schedule one large model at a time on Eureka.** Its GPU has a single
96 GiB allocation. On Ord, Gufo reads weights from the same NVMe drive
used for LTX-2.5 renders. Stop the model service before a large render.
At the December 13 inventory check, both DeepSeek servers and MiniMax were stopped.
Ollama listed Ornith with no model loaded.
[December inventory and trial results](../workflow-diagrams/local-model-inventory.20261213.json)

[Ord measurements](../development/sessions/20261212.model_deepseek_flash_explore_v2.md#ord-measurements) · [Start MiniMax E93](../development/sessions/20261204.model_minimax_h3_v2.md#start-the-installed-model) · [October comparison](../development/sessions/20261021.model_deepseek_flash_explore.md#warm-comparison-and-functional-checks)

### Run Codex on Rizal with DeepSeek on Ord

Run these commands **on Rizal** from the directory you want Codex to use.
Files, shell commands and tests stay on Rizal. The launcher sends model
requests, including any file contents Codex reads, through SSH to Ord.
Only Rizal needs the Codex CLI.

The [Python launcher](../../examples/codex-ord.py) needs Python 3.11 or newer,
noninteractive SSH access to `ord` and the existing Gufo installation.
The examples assume an Izzi checkout at `~/src/izzi`. On first setup,
save the [Ord configuration](../../examples/config.toml.deepseek-v4.1-ord) as
`~/.codex/config.toml.deepseek-v4.1-ord`. The launcher reads that file in
a temporary Codex home. Your usual `~/.codex/config.toml` stays in place.

Check the connection first. The launcher opens the tunnel, starts or reuses
the service and checks the model ID and context. Codex then runs `pwd` and
reports your current directory.

```bash
python3 ~/src/izzi/examples/codex-ord.py --check
```

Start an interactive session with read-only access.

```bash
python3 ~/src/izzi/examples/codex-ord.py
```

For edits, add `--workspace-write`. For a single task in a repository, use
`--exec "Explain the changes in this working tree."`. Each session starts
with a fresh Codex home, so the interactive client may ask you to confirm
that you trust the folder.

Gufo accepts one request at a time through the Responses API at
`http://127.0.0.1:18081/v1`. The model ID is `ds41-1017-ud-iq2-xxs`.
No hosted API key is needed. Codex 0.177.4 warns about fallback metadata
for this model. The configuration sets the 32,768-token context explicitly.

Exiting closes the tunnel and removes the temporary Codex home. Gufo
stays running on Ord. When other clients are finished, free the memory
before rendering video.

```bash
python3 ~/src/izzi/examples/codex-ord.py --stop
```

[Manual startup and SSH tunnel](../development/sessions/20261212.model_deepseek_flash_explore_v2.md#use-1017-on-ord) · [Manual Codex profile](../development/sessions/20261212.model_deepseek_flash_explore_v2.md#optional-codex-client-on-rizal)

### Software and review paths

Solid lines connect local tools. Dotted lines connect hosted providers.
Arrows into human review identify routes with saved media to inspect.
MiniMax H3 is the video family. The hosted DeepSeek V4 Pro and Flash
entries refer to the [August interstitials](../development/sessions/20260817.fal.ai_stage_2.md#521-host-and-model-map-visual-form-of-52).

![Local software includes MiniMax M3.1 Flash E93 on Eureka, DeepSeek V4.1 Flash 1017 on Ord and LTX-2.5 animation on Ord. Dotted paths show hosted services.](../workflow-diagrams/workflow-hardware-software-diagram.svg)

<details>
<summary>Editable compute software graph and labels</summary>

<!-- diagram: workflow-hardware-software-diagram -->
```mermaid
flowchart LR
    I["devp.ac<br/>Planning and generation control"]
    subgraph SOFTWARE["Custom Software"]
        direction TB
        NATIVE["FFmpeg / Inkscape / Ghostscript<br/>python scripted utilities"]
        CARTO["Cartofreako<br/>cartographic visualization"]
        IZZI["Izzi<br/>2D / 4D visualization"]
        CLUSTEROPS["Clusterops<br/>ansible, python utilities"]
        REPLAY["Local animation · Python<br/>CPU replay · saved poses, audio and captions"]
    end
    subgraph DATABASE["Local Database"]
        direction TB
        IPINFO["Ipinfo"]
    end
    subgraph LOCALAI["Local AI"]
        direction TB
        AUDIO["Kokoro voices + Whisper checks<br/>rizal CPU · current HLT audio"]
        PRIOR["Qwen image edits + Higgs speech<br/>eureka · Qwen 2511 / 2.1 edits and Higgs TTS v2<br/>ord · Higgs TTS 3 voice audition"]
        MOSS["MOSS-Image-Base + appearance LoRA<br/>rizal GPU · HLT step 512 accepted<br/>Duotone museum plates"]
        SAM["SAM 2.1 segmentation<br/>rizal CPU · saved pose extraction"]
        DS41["DeepSeek V4.1 Flash 1017<br/>ord · Gufo 0.41.0 / ROCm 10.1.0<br/>32,768 tokens · Codex on rizal"]
        E93["MiniMax M3.1 Flash E93<br/>eureka · ROCmFPX 0.7.0-dev / Vulkan<br/>2,048 tokens · text and code"]
        DS["DeepSeek V4 Flash 0731<br/>eureka · ds4 / ROCm · 4,096 tokens<br/>October baseline · fallback"]
        ORN["Ornith 1.5 · 35B<br/>eureka · Ollama · Q4_K_M<br/>Short prompt comparison"]
        WAN["Wan2.2 TI2V 5B · local video<br/>eureka and ord · Duotone motion trials"]
        LTX["LTX-2.5 dev · local image-to-video<br/>ord · animate Seedance reference frames<br/>1080 × 1920 · 24 fps"]
        H3BASE["MiniMax H3 Base · prerequisites only<br/>eureka and ord imported H3 classes<br/>ord also passed the TorchAO int8 check"]
    end
    subgraph HOSTEDAI["Hosted AI"]
        direction TB
        CLOUD["Motion generation<br/>fal.ai · Seedance 2.0 · October canaries<br/>Seedance2AI · 2.0 Pro · November Duotone captures"]
        IMAGE["Image generation<br/>Saved HLT style frames and anchors"]
        H3MAX["MiniMax H3 Max · fal.ai<br/>Cat lip sync · prepared, unsubmitted<br/>Museum reference-to-video · awaiting approval"]
        FALTRIALS["fal.ai · proposed comparisons<br/>Wan 3.0 and Seedance 2.5 US motion<br/>Still edits · MiniMax Speech 2.8 HD auditions"]
        CODING["Coding<br/>Codex · GPT-family authoring"]
        HOSTEDDS["DeepSeek V4 Pro / Flash · hosted LLMs<br/>Time to Die AI interstitials · August"]
    end
    REVIEW["situationshipin.space<br/>Human review"]
    I --> DS41
    I --> E93
    I --> DS
    I --> ORN
    I --> WAN
    I --> LTX
    I --> H3BASE
    I -.-> CODING
    I -.-> HOSTEDDS
    I --> AUDIO
    I --> PRIOR
    I --> MOSS
    I --> SAM
    I --> NATIVE
    I --> CARTO
    I --> IZZI
    I --> CLUSTEROPS
    I --> REPLAY
    I --> IPINFO
    I -.-> CLOUD
    I -.-> IMAGE
    I -.-> H3MAX
    I -.-> FALTRIALS
    AUDIO --> REVIEW
    PRIOR --> REVIEW
    MOSS --> REVIEW
    SAM --> REVIEW
    WAN --> REVIEW
    LTX --> REVIEW
    NATIVE --> REVIEW
    CARTO --> REVIEW
    IZZI --> REVIEW
    REPLAY --> REVIEW
    CLOUD -.-> REVIEW
    IMAGE -.-> REVIEW
    classDef node fill:#e6e6e6,stroke:#666666,color:#222222,stroke-width:2px
    class I,AUDIO,PRIOR,MOSS,SAM,NATIVE,CARTO,IZZI,CLUSTEROPS,REPLAY,IPINFO,DS41,E93,DS,ORN,WAN,LTX,H3BASE,CLOUD,IMAGE,H3MAX,FALTRIALS,CODING,HOSTEDDS,REVIEW node
    style SOFTWARE fill:#d9d9d9,stroke:#999999,color:#222222
    style DATABASE fill:#d9d9d9,stroke:#999999,color:#222222
    style LOCALAI fill:#d9d9d9,stroke:#999999,color:#222222
    style HOSTEDAI fill:#d9d9d9,stroke:#999999,color:#222222
    linkStyle default stroke:#666666,color:#222222
```

</details>

### November model experiments

| Model and route | What ran or was prepared | Evidence |
| --- | --- | --- |
| **MiniMax H3 Base Ref2VA** on eureka and ord | Both Fedora 45 workers passed BF16 GPU checks and imported H3 classes. Ord also passed a TorchAO int8 forward pass. Local testing stopped before checkpoint loading or inference. The project had no recorded U.S. authorization for the weights. | [Ord prerequisite checks](../development/sessions/20261118.model_minimax_h3_explore.md#ord-verification-on-2026-11-20) · [Both workers on November 25](../development/sessions/20261125.moebius_style_transfer_stage_4.md#the-six-second-museum-comparison) |
| **MiniMax H3 Max Lip Sync** on fal.ai | For *Here Lies Trouble* (HLT), the team prepared a cat still and 6.375 seconds of Kokoro speech for `minimax/h3-max/lip-sync/image-to-video`. The local compositor confined a synthetic patch to the jaw and preserved the original PCM. The fal request stayed unsubmitted, with $0 spent. | Prepared input · Local validation · [H3 experiment](../development/sessions/20261118.model_minimax_h3_explore.md#cat-speech-experiment-and-integration-with-the-current-renderer) |
| **MiniMax H3 Max reference-to-video** on fal.ai | The six-second *Duotone 111* coat comparison paired the museum opening still with a matched prompt and seed for `minimax/h3-max/reference-to-video`. It stopped before upload or submission, pending approval for the frame and the estimated $0.96. | [Museum comparison record](../development/sessions/20261125.moebius_style_transfer_stage_4.md#separate-minimax-comparison) |
| **Seedance 2.0** on fal.ai and Seedance2AI | In October each provider delivered two accepted 15-second HLT shots. On November 17 the project proposed moving new HLT reference work to fal. On November 25, **Seedance2AI** supplied the ten-second Duotone coat shot and ten further 2.0 Pro takes. Those ten takes yielded 72 seconds and 864 registered poses for local playback. | [October provider comparison](../development/sessions/20261025.fal.ai_stage_3_production_details.md#1-accepted-deliverables-and-scope) · [Coat shot](../development/sessions/20261124.moebius_style_transfer_stage_3.md#seedance2ai-coat-trial--november-25-2026) · [November capture receipts](../development/sessions/20261125.moebius_style_transfer_stage_4.md#principal-capture-and-local-playback) |
| **Wan2.2 TI2V 5B** on eureka and ord | Both workers rendered local motion trials. In the matched six-second museum test, all three Wan runs left Stargirl seated in her pale jacket. The cut uses the Seedance coat change. The team also completed a Qwen-Image-2.1 still edit on eureka and a three-line Higgs TTS 3 audition on ord. | [Matched Wan runs](../development/sessions/20261125.moebius_style_transfer_stage_4.md#the-six-second-museum-comparison) · [Image and voice trials](../development/sessions/20261125.moebius_style_transfer_stage_4.md#local-image-and-voice-trials) |
| **Proposed fal.ai comparisons** | The November plan priced Wan 3.0 and Seedance 2.5 US against the Seedance 2.0 motion baseline. The stills shortlist included GPT Image 2.6, Nano Banana 2.1, Seedream 5.5 and FLUX.3. The voice auditions included Gemini, MiniMax Speech 2.8 HD and Qwen3-TTS. These comparisons remained at the planning stage. | [Motion shortlist, including general H3 Max image-to-video](../development/sessions/20261117.fal.ai_stage_4.md#video-comparison-for-motion-seeds) · [Three-route trial](../development/sessions/20261117.fal.ai_stage_4.md#broader-three-route-motion-comparison) · [Stills](../development/sessions/20261117.fal.ai_stage_4.md#current-image-models-comparison) · [Voice auditions](../development/sessions/20261117.fal.ai_stage_4.md#six-bounded-experiments-with-useful-decisions) |

The delivered 52:35.375 HLT episode replays frozen MOSS artwork, Seedance
poses and SAM masks on CPUs. FFmpeg assembles the picture with the saved
Kokoro dialogue and captions. The prepared H3 tests target a possible
revision to the cat's mouth performance. [HLT production and replay](../development/sessions/20261030.local_rendering_exploration_stage_5_durable_workflow.md)

### Local installations and trial dates

| Local model | Installed configuration | Recorded evidence |
| --- | --- | --- |
| **Lightricks LTX-2.5 dev** | ord, Radeon 8060S, BF16 with CPU offload. Local single-stage image-to-video uses character frames from the Seedance originals. | Three Duotone takes verified at 1080 × 1920 and 24 fps. Approved for Izzi video workflows on December 6. [Local character animation](visual/index.md#local-character-animation) · [Measured settings](../development/sessions/20261205.model_ltx-2.5_explore.md#recorded-ord-takes) · [Visual review](../development/sessions/20261205.model_ltx-2.5_explore.md#visual-review-of-the-three-deliveries) |
| **MOSS-Image-Base + appearance LoRA** | rizal; Quadro RTX 4000, SM75, 8 GiB physical VRAM; pinned isolated Python 3.12/FP16 offloading runtime. | Stage-2 pilot and step-512 refinement completed. Selected bird/scenery pixels are retained by the later CPU film. [Recorded recipe](../development/sessions/20261029.local_rendering_exploration_stage_4_durable_workflow.md#historical-moss-appearance-recipe); live GPU availability was not rechecked. |
| **SAM 2.1** | rizal CPU; saved `sam2.1_hiera_small.pt` and extraction masks. | Stage 5 reuses saved masks/poses without new inference in v7 or the full continuation. [Production boundary](visual/tool_moss_local.md). |

For text and code, see [local language models](#local-language-models).
The [October inventory](../workflow-diagrams/local-model-inventory.20261027.json)
records the original DeepSeek 0731 weight file and runtime revision.

<a id="devpac-compute-resources-2026-10-02"></a>
<a id="devpac-compute-resources-2026-10-27"></a>

## devp.ac compute resources

Rizal controls the jobs and the USB4 link carries large transfers between
eureka and ord. The October 27 inventory established the topology. The two
workers have identical Ryzen AI MAX+ 395 / Radeon 8060S hardware. Ord
leaves most of its unified memory available to the CPU. Eureka reserves
96 GiB of its unified memory for the GPU. Both workers reported Fedora 45
on December 13. Rizal's installed release package dates to November 27.
[October inventory](../workflow-diagrams/local-model-inventory.20261027.json) · [November worker review](../development/sessions/20261125.moebius_style_transfer_stage_4.md#fedora-45-worker-review)

![Rizal runs Codex and dispatches jobs. Eureka hosts MiniMax M3.1 Flash E93, DeepSeek V4 Flash 0731 and Ornith 1.5. Ord hosts DeepSeek V4.1 Flash 1017 and LTX-2.5.](../workflow-diagrams/devpac-compute-resources-diagram.svg)

<details>
<summary>Editable compute graph and labels</summary>

<!-- diagram: devpac-compute-resources-diagram -->
```mermaid
flowchart TB
    R["rizal · Codex client and local rendering<br/>Fedora 45 · Ryzen 9 3950X · 32 threads<br/>62.7 GiB host RAM<br/>Quadro RTX 4000 · 8 GiB physical VRAM<br/>Local models<br/>Kokoro-82M · faster-whisper-small<br/>MOSS-Image-Base · appearance LoRA<br/>SAM 2.1 CPU masks · MeanVC2 retained<br/>Native SVG · CPU animation · FFmpeg"]
    E["eureka: compute worker<br/>Fedora 45 · Ryzen AI MAX+ 395 · 32 threads<br/>Radeon 8060S · gfx1151<br/>31.1 GiB host RAM · 96 GiB GPU allocation<br/>Local models<br/>MiniMax M3.1 Flash E93 · Vulkan<br/>DeepSeek V4 Flash 0731 · fallback<br/>Ornith 1.5 · 35B · Ollama<br/>Qwen-Image-Edit-2511 / Qwen-Image-2.1<br/>Higgs Audio TTS v2 · Wan2.2 TI2V 5B<br/>MiniMax H3 Base · class imports only"]
    O["ord: compute worker<br/>Fedora 45 · Ryzen AI MAX+ 395 · 32 threads<br/>Radeon 8060S · gfx1151 · 62.54 GiB GTT limit<br/>125.1 GiB host RAM · 512 MiB reserved for GPU<br/>Local models<br/>DeepSeek V4.1 Flash 1017 · Gufo 0.41.0<br/>LTX-2.5 dev · local 1080p character animation<br/>Wan2.2 TI2V 5B · Duotone motion trials<br/>Higgs TTS 3 audition · MeanVC2 retained<br/>MiniMax H3 Base · imports and int8 check only<br/>Native SVG · FFmpeg · canonical deliveries"]
    LINK((" "))
    STORAGE[("Gold 20TB cold storage")]
    R -.->|SSH dispatch and status| E
    R -.->|SSH dispatch and status| O
    E <-->|USB4/Thunderbolt local link| LINK
    LINK <--> O
    LINK --- STORAGE
    classDef machine fill:#f1f1f1,stroke:#666666,color:#222222,stroke-width:2px
    class R,E,O,STORAGE machine
    style LINK fill:#666666,stroke:#666666,color:#222222
    linkStyle default stroke:#666666,color:#222222
```

</details>

The Gold 20TB storage branches from the workers' USB4 link in the reviewed
topology. [Hardware layout review](https://github.com/bdekoz/situationshipin.space/issues/79)

| Host | Dated hardware and OS observations |
| --- | --- |
| rizal | The October inventory recorded a Ryzen 9 3950X, 32 logical CPUs and 62.7 GiB host RAM. The Stage 2 CUDA probe measured 8 GiB physical VRAM on the Quadro RTX 4000. On December 1, `/etc/fedora-release` reported Fedora 45 and RPM dated the installation of `fedora-release-common` 45 to November 27. |
| ord | Ryzen AI MAX+ 395 / Radeon 8060S, 32 logical CPUs and 125.1 GiB host RAM. The December 13 kernel check showed 512 MiB reserved for the GPU. The GPU can address up to 62.54 GiB of host memory through GTT. This is part of the same physical memory. |
| eureka | The November 25 check recorded the same CPU/GPU model and 32 logical CPUs, with 31.1 GiB host RAM. The December 13 kernel check confirmed the 96 GiB GPU allocation. |

On October 27, both `thunderbolt0` interfaces were UP. Their recorded
link-local addresses were ord **169.254.4.107** and eureka **169.254.31.134**.

### Established compute queues and delivery history

<details>
<summary>October 2–4 distributed queues and completed Decasia deliveries</summary>

The following October 2–4 records document completed work and the queue
implementation. Their dated performance and delivery observations remain
historical; the inventory above supplies the current OS and memory labels.

The direct USB4 link uses `thunderbolt0`: ord **169.254.4.107**, eureka
**169.254.31.134**. Use these addresses for authenticated resumable rsync
between workers. Keep large masters and pass statistics off rizal's data
path. Verify SHA-256 before accepting transferred input, and verify and
atomically publish final output files and receipts on ord. The first 74.8 GB
master transfer completed in approximately two minutes over this link;
the destination hash matched the verified source.

For the approved decasia-agesia render, rizal runs
`decasia-agesia-work-queue.service`, implemented by
`coordinate-decasia-agesia.py`.
It owns `outputs/decasia-agesia/full/work-queue.json` and launches
`run-decasia-agesia-queue-job.py`
on either worker. Each whole-film HEVC pass, lossless rotation/retiming, and
rotated HEVC verification is a separate dependency-gated job. Successful
stage receipts survive controller restarts; remote stage locks prevent
duplicate execution. The preserved first pass is pinned to its existing
ord process; remaining stages can be claimed by either host.

Keep the approved 10-bit `libx265` veryslow two-pass encoder and upload size
cap. That encoder uses CPUs; GPU allocation does not change the quality
settings. For version 1, horizontal outputs come from rotating the vertical
footage 90°, with no separate horizontal artwork render. Its delivery set
contains normal and half-speed outputs in both orientations, as lossless
MKV and HEVC MP4.

The full timing, quality, verification, host paths, and live deployment
record are in the [decasia-agesia plan](../development/sessions/20261001.short_center_frame_2_screen_decay.md).
`decasia-agesia-completion.service` on rizal watches the final ord receipts
and sends the requested desktop alert after all eight files are verified,
or after a recorded pipeline failure.

**Delivery status, October 3:** the devp.ac queue completed all nine stages
at 6:43 a.m. Pacific, with eight verified 4K outputs on ord. All four HEVC
copies are within the requested 0.5–1.0 GB size range. The normal vertical
HEVC is also on rizal at
`outputs/decasia-agesia/full/deliveries/decasia-agesia-full-vertical-a-normal-youtube-hevc.mp4`,
with its transfer checksum verified. The
[final delivery record](../development/sessions/20261001.short_center_frame_2_screen_decay.md#final-delivery-record-october-3-2026)
lists exact sizes, artifact locations, and verification receipts. The desktop
completion notification was sent at 6:48 a.m. Pacific.

**Version 2 full production approved, October 3:** the
[current full production plan](../development/sessions/20261003.decasia_agesia_version_2_full.md)
specifies one 4K vertical, normal-speed film: blue `rgb(0,0,255)` alpha
uses all 20 film algorithms once; red `rgb(255,0,0)` beta uses all 18
video algorithms once, then fills the last two cycles randomly from TV
broadcast and satellite. Canonical `20190325_palm_springs_pool_2.mp4`
is rotated 90° clockwise to fill the vertical frame without cropping or
stretching. The complete schedule is 6:32.2 at 30 fps.
Rizal's `decasia-agesia-v2-full.service` runs
`coordinate-decasia-agesia-v2.py`;
ord and eureka claim chunks from its shared queue and run
`render-decasia-agesia-v2-full.py`.
Verified eureka results transfer directly to ord over USB4. Ord assembles
the lossless MKV and encodes the size-targeted 10-bit HEVC through
`finish-decasia-agesia-v2-safe.py`,
which disables FFmpeg interactive stdin while preserving the frozen renderer
and manifest. Rizal receives
the verified HEVC and completion alert. Current outputs are under
`outputs/decasia-agesia/version-2/full/`. The earlier pool-3
[60-second review](../development/sessions/20261003.decasia_agesia_version_2.md)
is preserved separately; version 1's completed queue and files remain separate.

**Version 2 deliveries complete, October 4:** the original 4K HEVC was
verified on rizal at 12:07 a.m. Pacific (984,413,856 bytes). The additional
user-requested 1080×1920 half-speed derivative completed verification and
delivery at 4:48 a.m. Pacific (982,123,141 bytes; duration 13:04.4).
The [final delivery record](../development/sessions/20261003.decasia_agesia_version_2_full.md#final-delivery-record-october-4-2026)
lists both paths, sizes, checksums, and verification receipts.
Rizal's separate `decasia-agesia-v2-half-speed-1080p.service` runs
`derive-decasia-agesia-v2-half-speed.py`;
eureka encodes from the verified HEVC received over USB4, and rizal receives
the verified result and a separate completion notification. Its outputs
are under `outputs/decasia-agesia/version-2/half-speed-1080p/`.

The October 4 all-18 video-algorithm review is also verified on rizal at
`outputs/decasia-agesia/video-18-black-white/deliveries/video-18-black-white-titled-1080p-hevc.mp4`:
54 seconds, three seconds per algorithm, black on white, 1080×1920,
with bottom-center Atkinson Hyperlegible Next titles. All six VCR forms
occupy the first 18 seconds and passed visibility checks in the encoded file.

The user requested a second review because the first retained recognizable
canonical footage in its effect texture. The current
[version 3 video-space plan](../development/sessions/20261004.decasia_agesia_version_3_videospace.md)
uses a visible moving black moiré background over fuchsia (#FF00FF), built
with the native moiré API, with no canonical video or source images.
All 18 video algorithms receive three three-second variations: 54 slots,
162 seconds, 1080×1920. Algorithm titles are uppercase, with italic
variation labels immediately below. Ord runs the native worker and
12 raster workers through `decasia-v3-videospace-round-2.service`; all 54
native parameter sets have passed preflight. All 162 render chunks and
4,860 lossless RGB frames are verified. A separate finisher encodes the
18 nine-second algorithm blocks through six parallel x265 veryslow CRF 12
jobs, then joins them without re-encoding and checks the complete file.
The separate production directory is
`outputs/decasia-agesia/version-3/videospace-round-2/`.
Rizal's `decasia-v3-videospace-delivery.service` receives the verified
10-bit HEVC, checks its SHA-256, and sends the completion notification.

**Version 3 review complete, October 4 at 9:42 a.m. Pacific:** the
162-second moiré-on-fuchsia review passed full decoding and lossless frame
checks, and its 164,285,981-byte HEVC is SHA-256-verified on rizal at
`outputs/decasia-agesia/version-3/videospace-round-2/deliveries/decasia-agesia-v3-videospace-fuchsia-3-variations-1080p-hevc.mp4`.
The desktop completion notification was sent. The
[final delivery record](../development/sessions/20261004.decasia_agesia_version_3_videospace.md#final-delivery)
includes the checksum, receipts, encoded canary, and retained ord master.

The [version 4 film-space plan](../development/sessions/20261004.decasia_agesia_version_4_filmspace.md)
applies the same review setup to all 20 film algorithms: moving black
moiré on RGB (0,255,0), three three-second variations per algorithm,
uppercase titles with italic variation labels, 1080×1920, 180 seconds.
Its separate native worker selects film-family forms. Ord runs
`decasia-v4-filmspace.service`; rizal's
`decasia-v4-filmspace-delivery.service` collects the verified HEVC and
sends the completion notification. Outputs are under
`outputs/decasia-agesia/version-4/filmspace/`.

**Version 4 film review complete, October 4 at 12:11 p.m. Pacific:** all
60 variations and 5,400 lossless RGB frames are verified. The 180-second,
509,756,075-byte HEVC passed full decoding and is SHA-256-verified on rizal
at `outputs/decasia-agesia/version-4/filmspace/deliveries/decasia-agesia-v4-filmspace-green-3-variations-1080p-hevc.mp4`.
The desktop completion notification was sent. Its
[final delivery record](../development/sessions/20261004.decasia_agesia_version_4_filmspace.md#final-delivery)
includes the checksum, receipts, encoded canary, and retained ord master.

</details>

## Workflow

![Plan with MiniMax M3.1 Flash E93 on Eureka or DeepSeek V4.1 Flash 1017 on Ord. Produce with Seedance references and LTX-2.5. Four review decisions return to planning.](../workflow-diagrams/workflow-v2-loop-diagram.svg)

<details>
<summary>Editable workflow graph and labels</summary>

<!-- diagram: workflow-v2-loop-diagram -->
```mermaid
flowchart LR
    PLAN["<b>1. PLAN</b><br/>Plan audio, visual style and motion<br/>ord · DeepSeek V4.1 Flash 1017<br/>eureka · MiniMax M3.1 Flash E93<br/>eureka · Ornith 1.5<br/>Fallback · DeepSeek V4 Flash 0731"]
    PRODUCE["<b>2. PRODUCE</b><br/>Native SVG, engraving and MOSS stills<br/>Hosted Seedance takes and references<br/>Local LTX-2.5 on ord · 1080p animation<br/>Local Wan trials · replay saved poses<br/>Render and mux with locked audio"]
    REVIEW["<b>3. REVISE</b><br/>Digital checks and exact receipts<br/>Human KEEP / REVISE<br/>Print proof or audiovisual review"]
    PLAN --> PRODUCE
    PRODUCE --> REVIEW
    REVIEW -->|stage 1| PLAN
    REVIEW -->|stage 2| PLAN
    REVIEW -->|pilot| PLAN
    REVIEW -->|release| PLAN
    classDef local fill:#e6e6e6,stroke:#666666,color:#222222,stroke-width:2px
    class PLAN,PRODUCE,REVIEW local
```

</details>

The four feedback edges carry the stage name, so every `REVISE` decision returns to the same stage's plan with its evidence attached.
The [rendered workflow diagram](../workflow-diagrams/workflow-v2-loop-diagram.svg)
uses three equal gray boxes on one horizontal row. All feedback arrows run below
the middle box and enter the bottom of PLAN, as requested in
[review #78](https://github.com/bdekoz/situationshipin.space/issues/78).

## Stage gates

- Visual-styling `KEEP` unlocks video-production.
- Audio `KEEP`, together with visual-styling `KEEP`, unlocks video-production.
- Both approvals are published portal artifacts (`visual-styling.json`, `audio.json`) carrying `KEEP` or `REVISE`.
- These gates govern new video production. An explicit owner request can
  separately authorize publication of an already-produced artifact for
  review; that permission does not mark its creative result accepted or
  authorize more production. The October 27 Stage 4 publication records
  that distinction against the exact source and proxy hashes.
- The four development stages (stage-1, stage-2, pilot, release) and their
  review→plan feedback edges are enumerated in
  `workflow-stages.json`, checked by
  `scripts/check-workflow-stages.py`.

## Provenance and diagram files

The [August host/model map](../development/sessions/20260817.fal.ai_stage_2.md#521-host-and-model-map-visual-form-of-52)
records the original hosted models. The [October 27 inventory](../workflow-diagrams/local-model-inventory.20261027.json)
records the original Eureka models and host observations.
The [November 17 publication](../development/sessions/20261117.workflow_diagrams_and_hlt_review.md)
put the MOSS/SAM and CPU replay update on the review portal. The December 1
revision incorporates the November experiment results. The December 6
revision adds LTX-2.5 on Ord to the software, hardware and production diagrams.
The [December 13 inventory](../workflow-diagrams/local-model-inventory.20261213.json)
distinguishes the two DeepSeek checkpoints, MiniMax M3.1 Flash E93 and Ornith 1.5.

Edit the three tagged Mermaid blocks in this file. The fixed SVG renderer
keeps the reviewed grayscale groups, host triangle and four stage feedback
arrows. It writes Mermaid sources, layout configurations, SVGs, PNGs and a
hash manifest to `outputs/workflows-v2/20261213-local-models/`.
The tracked SVGs in `resources.static/workflows/` are the documentation images.
The review site uses `situationshipin.space/scripts/publish-workflow-diagrams.mjs`
for separate publication. [Compute layout review](https://github.com/bdekoz/situationshipin.space/issues/80) · [Hosted-label review](https://github.com/bdekoz/situationshipin.space/issues/82) · [Public review index](https://situationshipin.space/review/workflow-v2-diagram-index/)

Recreate the packet with the pinned renderer and the installed Chrome browser.

```sh
PUPPETEER_SKIP_DOWNLOAD=1 npm install --prefix /tmp/izzi-documentation-mermaid --no-audit --no-fund --ignore-scripts @mermaid-js/mermaid-cli@11.16.0 mermaid@11.16.1 puppeteer@24.16.0
python3 scripts/render-workflow-diagrams.py --mmdc /tmp/izzi-documentation-mermaid/node_modules/.bin/mmdc --outdir outputs/workflows-v2/20261213-local-models --update-doc-images
```
