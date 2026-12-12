# Generative movement families

Choose what moves, the path it follows and the time it takes. Sample the
same path with different easing to change the speed along it. For example,
two layers can leave together and arrive together while passing the
midpoint at different times. [Path and camera guide](generative_movement/movement.md)

## Choose a movement

| Task | Input and output | Implementation and example |
| --- | --- | --- |
| Move a camera or layer along a path | A movement document gives endpoints, duration and easing for a camera or layer. Izzi can follow a roulette trochoid, a Hamonshū motif, a surface-tension contour or one stroke of a beach feature. | [Movement API](html/izzi-svg-movement_8h.html) · [Asama camera and layers](../examples/movement-asama-loops.cc) · [Beach stroke example](../examples/wave-beach.movement.json) |
| Derive a path preview from footage | The extractor measures changes in grayscale frames and writes a camera estimate plus a motion trace. The preview reads the JSON and draws the path and its endpoints in SVG. | Frame sampler · [Native camera preview](../examples/movement-camera-preview.cc) |
| Animate native reference geometry | Orbit, radial ripple, breathing stroke, lattice drift, shape handoff and phase drift apply normalized progress to guilloche or moiré geometry. For discrete authored poses, the keyframe API resolves seeded motifs and route framing. | [Reference motion](html/izzi-svg-reference-motion_8h.html) · Motion checks · [Keyframe guide](generative_patterns/keyframes.md) |
| Build a frame sequence or time on-screen text | Frame-sequence helpers emit SVG fragments for fades, blinks, winks and swipes. Danmu overlays use timed text runs and lanes. The word-title workflow turns a document into timed paragraph videos. | [Sequence API](html/izzi-svg-sequences_8h.html) · Sequence behavior examples · [Danmu](generative_patterns/danmu.md) · [Word-title videos](visual_workflow/tool_docx_word_titles.md) |

## Examples and checks

Run `make movement-check` for the Asama example and native reference motion.
`make movement-review` builds a comparison with an extracted camera document
selected by `MOVEMENT_CAMERA_JSON`. [Generate the input and review](generative_movement/movement.md#estimate-a-pan-from-a-clip) · [Camera gallery](https://situationshipin.space/review/generation-movement-20260814/)

For effects applied to the moving picture, see [Glitch](generative_movement/screen-glitch.md).
For frame size, encoding and playback checks, see [1080p video production](visual_workflow.md#1080p-video-production).
