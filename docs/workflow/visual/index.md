# Visual workflow

[Manual](../../../index.md) › [Workflows](../index.md)

Choose a route for graphics, motion and video, or print and publication.
[Compare visual tasks](../../using.md#visual) or start with the
[shared method and review guides](#shared-method-and-review). The
[production loop](../index.md#workflow) covers planning and review.
The [development index](../../development/index.md) tracks production results.

## Choose a production route

### Graphics

| Route | Detailed documentation |
| --- | --- |
| SVG authoring | [Family guides](../../../index.md#documentation) · [Rendered examples and source](../../examples/index.md#as-rendered-svg) |
| Form studies and compositions | [Placing and combining forms](../../composition/index.md) · [Build the two example books](../../examples/workflows.md) · [Check coverage](../../examples/workflows.md#what-each-workflow-checks) |
| Typed graph boundary | [Graph data, layout and resolved scenes](../../graph.md), [Kusama and chord rendering](../../generative/visualization/kusama-and-chord.md) |
| Geometry and polyhedra | [C++ mesh construction, planar nets and the illustrated atlas](../../generative/geometry.md) |
| Guilloche engraving fields | [Indexed cuts, eccentric lace, routed braids, relief ruling and plate paint](../../generative/patterns/guilloche-expanded-field.md) |
| Portrait engraving | [Turn a photograph into vector cuts](../../generative/raster_transformations.md#portrait-engraving) · [Tapered cut controls](../../generative/raster_transformations.md#tapered-cut-controls) · [C++ API](../../generative/raster_transformations.md#portrait-engraving-c-api) |

<a id="supercut-usage"></a>

### Motion and video

| Route | Detailed documentation |
| --- | --- |
| 1080p video production | [Choose a canvas, prove the edit and verify the master and screening copy](#1080p-video-production) |
| MOSS appearance and local animation | [Pinned appearance history, saved-asset CPU replay and full-episode review](tool_moss_local.md) |
| Duotone 111 museum cut | [Portrait episode, locked sound and captions, and decoded-picture verification](../../development/sessions/20261125.moebius_style_transfer_stage_4.md#november-26-fourth-review) |
| Seedance image-to-video | [Provider adapter and delivery contract](tool_seedance.md) |
| Local LTX-2.5 character animation | [Animate a reference drawing on ord and review the resulting performance](#local-character-animation) |
| Guilloche reels and title cards | [Native field animation and compact film delivery](tool_guilloche.md) |
| Frame construction | [Camera paths and layer timing](../../generative/movement/index.md) · [Film and signal effects](../../generative/movement/screen-glitch.md) |
| Supercut | [Single cuts and batch jobs](supercut.md#supercut-usage) · [Output tiers](supercut.md#output-tiers) · [Checks](supercut.md#checks) |
| Vertical podcast shorts | [One-column camera layouts, platform profiles and the Episode 3 canary](video-short-forms.md) |
| DOCX word title videos | [Timed words, paragraph clips, layered reels and Instagram exports](tool_docx_word_titles.md), [examples](../../../examples/docx-word-titles/README.md) |

### Print and publication

| Route | Detailed documentation |
| --- | --- |
| Shadow type for signage | [Choose Outside, Incised or Incised-CCW90, select a solar hour and print at the modeled scale](tool_shadow_type.md) |
| Portrait and print editions | [DLH engraving, holiday/anniversary editions, print exports and checks](tool_portrait_print.md) |
| Epson P9000 color proofs | [Choose swatches, check the output profile and compare prints on metallic glossy paper](epson-p9000.md) |
| Print books, mobile PDFs and EPUB | [Publication workflow](tool_publication.md), [manifest and CLI reference](../../publication.md), [standalone example](../../../examples/publication/README.md) |

Screenplay formatting from reviewed transcripts belongs to
[Audio → Transcription](../audio/index.md#transcription), with its
[transcription enrichment guide](../audio/transcription-enrichment.md).

## 1080p video production

Choose the viewing orientation and the edit clock before rendering. Izzi has shipped landscape review cuts at 1920 × 1080, portrait dialogue at 1080 × 1920, and native plate reels in both orientations. The choice affects framing, caption placement and which timings the finished files must preserve.

1. **Set the picture and timing.** Record the source clip or scene recipe, canvas, frame rate and edit length. For a dialogue edit, lock the sound, caption cues and chapter positions. For a plate reel, set the length of each slot and the frame on which the artwork must clear the screen. [Visual preparation and assembly](etl.md) · [Guilloche exit timing](tool_guilloche.md#complete-background-exits-and-verification)
2. **Prove a short passage.** Render a cut, gesture or transition at the intended framing. Watch it at speed, then inspect the decoded frames around the change. Check caption clearance and audio sync when the passage contains speech. Keep the accepted inputs and frame positions for the full render. [Review proofs](proofs.md) · [Character and prop review](#local-character-animation)
3. **Render and assemble.** Fit, crop or rotate each shot as the edit requires. Assemble picture, sound, subtitles and chapters on the agreed clock. Make a master at the delivery resolution and a smaller screening copy when the audience needs one. The examples below give the actual encoding choices for each production.
4. **Verify the delivered files.** Use `ffprobe -show_streams -show_chapters -show_format` to inspect dimensions, frame rate, duration and tracks. Compare frame counts, cue and chapter timing, and any required color tags with the edit. Decode representative frames around cuts and exits. For locked sound, compare decoded master audio with the approved PCM. Record the output hashes alongside the settings. Workprint delivery checks · [Guilloche reel verification](tool_guilloche.md#complete-background-exits-and-verification)

| Production | Master and screening copy | Verification or recipe |
| --- | --- | --- |
| Landscape cut from existing footage | The 1920 × 1080 Matroska tier preserves source aspect by padding and uses H.264 with FLAC audio. The 640 × 360 proxy uses H.264 and AAC. | `make supercut-check` creates its own source clip and verifies the cut and resume path. [Supercut recipe](supercut.md) |
| Native guilloche reel | The same edit ships at 1080 × 1920 and rotated 90° clockwise at 1920 × 1080. Both use 30 fps, square pixels and limited-range Rec.709 with identical encoded audio. | Decode the exits and compare the two orientations against the same frame and audio timeline. [Clip rendering and delivery](tool_guilloche.md#clip-rendering-and-compact-delivery) |
| Duotone 111 dialogue workprint | The 1080 × 1920 master has 70,022 frames at 24 fps, FLAC sound, 1,044 selectable caption cues and 12 chapters. The 432 × 768 screening MP4 keeps the timeline with AAC sound and selectable captions. | The delivery script checks decoded PCM and subtitle text. The receipt records the edit length and both file hashes. [Screening and director’s notes](../../development/sessions/20261207.video_project_duotone_workprint_3.md#december-8-screening-and-directors-notes) · Workprint receipt |

For timed typography, the word-title workflow carries a silent, 3,990-frame edit into a 1080 × 1920 export and records the framing and text checks. [Portrait word-title export](tool_docx_word_titles.md#additional-1080p-vertical-instagram-export)

### Try the portrait edit

Play the two-second screening copy with subtitles enabled, or open the master to inspect the full-resolution cut and lossless sound. [Screening MP4](../../../examples/portrait-delivery/portrait-screening.mp4) · [Portrait master](../../../examples/portrait-delivery/portrait-master.mkv)

Run `make portrait-delivery-check` from a fresh checkout with Python 3, FFmpeg (libx264, FLAC and AAC) and ffprobe on your path. The target verifies the checked-in pair, generates fresh picture, PCM and text, and writes the verified copies to `build/cmake/tests/portrait-delivery/`. Generation and verification script

| Time at 24 fps | What to look and listen for |
| --- | --- |
| Frames 0–23 | The blue shot has a white patch in the upper left. The first chapter starts in silence. |
| Frame 24 (1.000 s) | The picture cuts to orange with the patch in the lower right. The 880 Hz tone, selectable “Second shot” subtitle and second chapter all start here. |
| Frames 30, 36 and 48 | The tone ends at frame 30, the subtitle ends at frame 36 and the two-second program ends at the frame 48 boundary. |

The check decodes all 48 frames in each delivery, reads subtitle and chapter times, compares the master audio sample for sample and checks the AAC against the reference on each video frame. To verify a copied pair, run `python3 scripts/check-portrait-delivery.py --verify-only --output DIRECTORY`.

## Local character animation

Izzi approved local **LTX-2.5 image-to-video** for its video workflows on
December 6, 2026. Start with a frame from the character reference and describe
the new action. The Duotone trial used Seedance frames on ord, generated at
1088 × 1920, and cropped four columns per side for a 1080 × 1920, 24 fps
master. [Render settings and measured takes](../../development/sessions/20261205.model_ltx-2.5_explore.md#recorded-ord-takes)

Watch the take at speed, then step through any change in the character’s
silhouette or palette and the frames where a hand picks up or releases a prop.
For a brief drawing error, a tracked paint correction can preserve the
performance. If the gesture itself is wrong, guide a revised take with a
drawing of the intended contact. Save accepted takes with their source frame
and render receipt. [Duotone visual review and revisions](../../development/sessions/20261205.model_ltx-2.5_explore.md#visual-review-of-the-three-deliveries)

<a id="document-map"></a>

## Shared method and review

| Guide | Scope |
| --- | --- |
| [Visual method](method.md) | Visual passes and project methods |
| [Facial landmarks](facial_landmarking_method.md) | Eye, nose and mouth masks for the Time to Die study |
| [Visual experiments method](visual_experiments_method.md) | Form-first experiments and comparison design |
| [Style packs](style_packs.md) | Style frames and aesthetic proofs |
| [Motion grammar](motion_grammar.md) | Motion seeds, canary grammar and camera tracks |
| [Camera tracking routes](camera_tracking_routes.md) | Route waypoints and derived camera tracks |
| [Visual preparation and assembly](etl.md) | Keyframes, filmstrips, proxies, hashing and episode assembly |
| [Proofs and review surfaces](proofs.md) | Physical proofs, screen reviews and production evidence |
| [Visual experiments](visual_workflow_experiments.md) | Historical first-pass material |
| [Organization proposal](reorganization_proposal.md) | Historical directory proposal |
