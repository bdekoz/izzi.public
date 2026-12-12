# Visual workflow

Workflow navigation: [Using](using.md) · [General](workflows.md) ·
[Audio](audio_workflow.md).

Visual workflows cover native graphics, motion and video, print and publication.
Choose a route below; [Using](using.md#visual) describes each route's full scope.
The [general workflow](workflows.md#workflow) supplies shared planning and
review stages. The [development index](development/index.md) links production
status and evidence.

## Choose a production route

### Graphics

| Route | Detailed documentation |
| --- | --- |
| SVG authoring | [Family guides](../index.md#documentation) · [Rendered examples and source](examples_detail.md#as-rendered-svg) |
| Form studies and compositions | [Placing and combining forms](composition.md) · [Build the two example books](development/examples-workflows.md#what-each-workflow-checks) |
| Typed graph boundary | [Graph data, layout and resolved scenes](graph.md), [Kusama and chord rendering](generative_visualization/kusama-and-chord.md) |
| Geometry and polyhedra | [C++ mesh construction, planar nets and the illustrated atlas](development/20261129.non_platonic_geometry.md) |
| Guilloche engraving fields | [Indexed cuts, eccentric lace, routed braids, relief ruling and plate paint](generative_patterns/guilloche-expanded-field.md) |
| Portrait engraving | [Native photograph-to-vector API](portrait.md), [tapered cut controls](development/20261113_portrait_rendering_api.md#tapered-cut-controls) |

### Motion and video

| Route | Detailed documentation |
| --- | --- |
| 1080p video production | [Choose a canvas, prove the edit and verify the master and screening copy](#1080p-video-production) |
| MOSS appearance and local animation | [Pinned appearance history, saved-asset CPU replay and full-episode review](visual_workflow/tool_moss_local.md) |
| Duotone 111 museum cut | [Portrait episode, locked sound and captions, and decoded-picture verification](development/sessions/20261125.moebius_style_transfer_stage_4.md#november-26-fourth-review) |
| Seedance image-to-video | [Provider adapter and delivery contract](visual_workflow/tool_seedance.md) |
| Guilloche reels and title cards | [Native field animation and compact film delivery](visual_workflow/tool_guilloche.md) |
| Frame construction | [Camera paths and layer timing](generative_movement.md) · [Film and signal effects](generative_movement/screen-glitch.md) |
| Supercut | [Review-cut contracts and checks](supercut.md), [usage examples](#supercut-usage) |
| DOCX word title videos | [Timed words, paragraph clips, layered reels and Instagram exports](visual_workflow/tool_docx_word_titles.md), [examples](../examples/docx-word-titles/README.md) |

### Print and publication

| Route | Detailed documentation |
| --- | --- |
| Shadow type for signage | [Choose the raised or recessed mounting, select a solar hour and print at the modeled scale](visual_workflow/tool_shadow_type.md) |
| Portrait and print editions | [DLH engraving, holiday/anniversary editions, print exports and checks](visual_workflow/tool_portrait_print.md) |
| Print books, mobile PDFs and EPUB | [Publication workflow](visual_workflow/tool_publication.md), [manifest and CLI reference](publication.md), [standalone example](../examples/publication/README.md) |

Screenplay formatting from reviewed transcripts belongs to
[Audio → Transcription](audio_workflow.md#transcription), with its
[transcription enrichment guide](transcription-enrichment_workflow.md).

## 1080p video production

Choose the viewing orientation and the edit clock before rendering. Izzi has shipped landscape review cuts at 1920 × 1080, portrait dialogue at 1080 × 1920, and native plate reels in both orientations. The choice affects framing, caption placement and which timings the finished files must preserve.

1. **Set the picture and timing.** Record the source clip or scene recipe, canvas, frame rate and edit length. For a dialogue edit, lock the sound, caption cues and chapter positions. For a plate reel, set the length of each slot and the frame on which the artwork must clear the screen. [Visual preparation and assembly](visual_workflow/etl.md) · [Guilloche exit timing](visual_workflow/tool_guilloche.md#complete-background-exits-and-verification)
2. **Prove a short passage.** Render a cut, gesture or transition at the intended framing. Watch it at speed, then inspect the decoded frames around the change. Check caption clearance and audio sync when the passage contains speech. Keep the accepted inputs and frame positions for the full render. [Review proofs](visual_workflow/proofs.md)
3. **Render and assemble.** Fit, crop or rotate each shot as the edit requires. Assemble picture, sound, subtitles and chapters on the agreed clock. Make a master at the delivery resolution and a smaller screening copy when the audience needs one. The examples below give the actual encoding choices for each production.
4. **Verify the delivered files.** Use `ffprobe -show_streams -show_chapters -show_format` to inspect dimensions, frame rate, duration and tracks. Compare frame counts, cue and chapter timing, and any required color tags with the edit. Decode representative frames around cuts and exits. For locked sound, compare decoded master audio with the approved PCM. Record the output hashes alongside the settings. Workprint delivery checks · [Guilloche reel verification](visual_workflow/tool_guilloche.md#complete-background-exits-and-verification)

| Production | Master and screening copy | Verification or recipe |
| --- | --- | --- |
| Landscape cut from existing footage | The 1920 × 1080 Matroska tier preserves source aspect by padding and uses H.264 with FLAC audio. The 640 × 360 proxy uses H.264 and AAC. | `make supercut-check` creates its own source clip and verifies the cut and resume path. [Supercut recipe](supercut.md) |
| Native guilloche reel | The same edit ships at 1080 × 1920 and rotated 90° clockwise at 1920 × 1080. Both use 30 fps, square pixels and limited-range Rec.709 with identical encoded audio. | Decode the exits and compare the two orientations against the same frame and audio timeline. [Clip rendering and delivery](visual_workflow/tool_guilloche.md#clip-rendering-and-compact-delivery) |

For timed typography, the word-title workflow carries a silent, 3,990-frame edit into a 1080 × 1920 export and records the framing and text checks. [Portrait word-title export](visual_workflow/tool_docx_word_titles.md#additional-1080p-vertical-instagram-export)

### Try the portrait edit

Play the two-second screening copy with subtitles enabled, or open the master to inspect the full-resolution cut and lossless sound. [Screening MP4](../examples/portrait-delivery/portrait-screening.mp4) · [Portrait master](../examples/portrait-delivery/portrait-master.mkv)

Run `make portrait-delivery-check` from a fresh checkout with Python 3, FFmpeg (libx264, FLAC and AAC) and ffprobe on your path. The target verifies the checked-in pair, generates fresh picture, PCM and text, and writes the verified copies to `build/cmake/tests/portrait-delivery/`. Generation and verification script

| Time at 24 fps | What to look and listen for |
| --- | --- |
| Frames 0–23 | The blue shot has a white patch in the upper left. The first chapter starts in silence. |
| Frame 24 (1.000 s) | The picture cuts to orange with the patch in the lower right. The 880 Hz tone, selectable “Second shot” subtitle and second chapter all start here. |
| Frames 30, 36 and 48 | The tone ends at frame 30, the subtitle ends at frame 36 and the two-second program ends at the frame 48 boundary. |

The check decodes all 48 frames in each delivery, reads subtitle and chapter times, compares the master audio sample for sample and checks the AAC against the reference on each video frame. To verify a copied pair, run `python3 scripts/check-portrait-delivery.py --verify-only --output DIRECTORY`.

## Supercut usage

`scripts/izzi-supercut.py` derives deterministic seed/review cuts from a
source file and records their provenance. Times are accepted as seconds,
`MM:SS`, or `HH:MM:SS`.

Single cut:

```bash
python3 scripts/izzi-supercut.py \
  --input resources.rizal/blade-runner/source.mkv \
  --begin 1:02:03.5 --length 30 --cut-number 4 \
  --tiers orig,1080p,proxy \
  --output-root outputs/ad-hoc/supercut
```

Batch (see `schemas/izzi.supercut-1.schema.json` for the `cuts` contract):

```bash
python3 scripts/izzi-supercut.py --batch cuts.json \
  --output-root outputs/ad-hoc/supercut --resume
```

Options: `--accurate` seeks after the input for frame-accurate re-encoded
tiers; `--fps` sets an output frame-rate target; `--dry-run` prints the
ffmpeg commands without running them; `--resume` skips outputs whose
recorded SHA-256 already matches.

Outputs land under the output root in `ssk.orig` (stream copy),
`ssk.1080p` (1920×1080 x264 qp18 + FLAC), and `ssk.proxy` (640×360 x264
crf23 + AAC), with the historical `-cut-N.mkv`, `-1080p.1.mkv`, and
`-360p.2.mkv` suffixes. Each run writes `manifest.json` (input hash, filter
graphs, codecs, geometry, per-output hashes) and `SHA256SUMS`.

The same contract is available in C++ through
`src/izzi-media-supercut.h` (`izzi::media::supercut`). Verify the toolchain
with `make supercut-check`, which runs the header contract test and a lavfi
smoke derivation.

## Document map

Shared visual method, preparation and review references support the routes
above.

| Guide | Scope |
| --- | --- |
| [Directory index](visual_workflow/index.md) | The same Graphics, Motion and video, and Print and publication navigation |
| [Visual method](visual_workflow/method.md) | Visual passes and project methods |
| [Visual experiments method](visual_workflow/visual_experiments_method.md) | Form-first experiments and comparison design |
| [Style packs](visual_workflow/style_packs.md) | Style frames and aesthetic proofs |
| [Motion grammar](visual_workflow/motion_grammar.md) | Motion seeds, canary grammar and camera tracks |
| [Camera tracking routes](visual_workflow/camera_tracking_routes.md) | Route waypoints and derived camera tracks |
| [Visual preparation and assembly](visual_workflow/etl.md) | Keyframes, filmstrips, proxies, hashing and episode assembly |
| [Proofs and review surfaces](visual_workflow/proofs.md) | Filmstrip and proxy review pages |
| [Visual experiments](visual_workflow/visual_workflow_experiments.md) | Historical first-pass material |
| [Organization proposal](visual_workflow/reorganization_proposal.md) | Historical directory proposal |

Navigation updated December 10, 2026. Dated experiments are recorded in the
session logs. The task guides above describe the current production routes.
