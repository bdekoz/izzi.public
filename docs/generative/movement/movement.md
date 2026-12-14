# Camera and layer paths

[Manual](../../../index.md) › [Movement](index.md)

A movement document describes a camera and any layers that move over it. The native API samples positions in viewport coordinates. The same camera document can be written by an author or estimated from footage. [Movement API](../../html/izzi-svg-movement_8h.html) · [Other movement and signal effects](index.md)

## Author a movement document

| Type | What it controls |
| --- | --- |
| `movement_document` | A viewport, total duration in seconds, one camera segment and zero or more layer segments. |
| `movement_segment` | A named path with start and end coordinates, its own duration and one of four easing curves. `sample_segment` takes elapsed seconds. |
| `movement_path` | A family and kind, numeric parameters, sample count and optional reversal. `sample_path` takes normalized progress. |

The path generator supports roulette trochoids, named Hamonshū motifs, surface-tension contours and individual Beach Features strokes. A line is enough for a simple pan. The Asama example uses a trochoid camera track and three layers over 194.733 seconds. It writes an `izzi.movement/1` document and draws its camera path with start and end markers. [Path generation and sampling](../../html/izzi-svg-movement_8h.html) · [Asama example](../../../examples/movement-asama-loops.cc)

With family `wave-beach`, choose a feature by its ID and a connected line by its zero-based `stroke`. The example follows the third swash limit between two points at the same height. Set the endpoints equal to trace a closed dome rim in place. [Parameters and geometry](../patterns/wave-beach-features.md#follow-a-mark) · [Editable movement document](../../../examples/wave-beach.movement.json)

Use `emit_movement_json` to serialize the document and `movement_from_json` to read it into C++. The native preview reads the camera segment and writes the sampled path to SVG. [Camera preview program](../../../examples/movement-camera-preview.cc)

## Estimate a pan from a clip

From the repository root, replace `clip.mp4` with the footage to sample. FFmpeg and ffprobe are required. The review target also uses Inkscape to rasterize the SVGs. Frame sampler · Review generator

```sh
python3 scripts/extract-movement.py --input clip.mp4 --out build/camera.movement.json
make movement-review MOVEMENT_CAMERA_JSON=build/camera.movement.json
```

By default the extractor samples two 160 × 90 grayscale frames per second. Between frames it records the shift of the brightness centroid and the mean absolute pixel difference in `motion_trace`. It maps the cumulative shift to a straight pan in a 1920 × 1080 viewport. The preview draws this start-to-end pan. Inspect the per-sample trace in the original JSON for changes during the clip.

## Examples and checks

Run `make movement-check` for the Asama output and the native reference-motion test. To animate the artwork itself, the reference-motion API applies orbit, ripple, stroke, lattice, handoff and phase changes to native geometry. Use the keyframe guide for seeded still compositions and the production workflow for timing, sound and encoded delivery. [Reference-motion API](../../html/izzi-svg-reference-motion_8h.html) · [Keyframe guide](../patterns/keyframes.md) · [1080p production workflow](../../workflow/visual/index.md#1080p-video-production)
