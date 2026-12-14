# Generative movement families

[Manual](../../../index.md)

Choose what moves, the path it follows and the time it takes. Sample the
same path with different easing to change the speed along it. For example,
two layers can leave together and arrive together while passing the
midpoint at different times. The [camera and layer guide](movement.md)
shows how to write, extract and preview an `izzi.movement/1` document.

## Choose a movement

| Task | Input and output | Implementation and example |
| --- | --- | --- |
| Move a camera or layer along a path | A movement document gives endpoints, duration and easing for a camera or layer. Izzi can follow a roulette trochoid, a Hamonshū motif, a surface-tension contour or one stroke of a beach feature. | [Movement API](../../html/izzi-svg-movement_8h.html) · [Asama camera and layers](../../../examples/movement-asama-loops.cc) · [Beach stroke example](../../../examples/wave-beach.movement.json) |
| Derive a path preview from footage | The extractor measures changes in grayscale frames and writes a camera estimate plus a motion trace. The preview reads the JSON and draws the path and its endpoints in SVG. | Frame sampler · [Native camera preview](../../../examples/movement-camera-preview.cc) |
| Animate native reference geometry | Orbit, radial ripple, breathing stroke, lattice drift, shape handoff and phase drift apply normalized progress to guilloche or moiré geometry. For discrete authored poses, the keyframe API resolves seeded motifs and route framing. | [Reference motion](../../html/izzi-svg-reference-motion_8h.html) · Motion checks · [Keyframe guide](../patterns/keyframes.md) |
| Build a frame sequence or time on-screen text | Frame-sequence helpers emit SVG fragments for fades, blinks, winks and swipes. Danmu overlays use timed text runs and lanes. The word-title workflow turns a document into timed paragraph videos. | [Sequence API](../../html/izzi-svg-sequences_8h.html) · Sequence behavior examples · [Danmu](../patterns/danmu.md) · [Word-title videos](../../workflow/visual/tool_docx_word_titles.md) |

## Examples and checks

Run `make movement-check` for the Asama example and native reference motion.
`make movement-review` builds a comparison with an extracted camera document
selected by `MOVEMENT_CAMERA_JSON`. [Generate the input and review](movement.md#estimate-a-pan-from-a-clip) · [Camera gallery](https://situationshipin.space/review/generation-movement-20260814/)

The [August assessment](assessment_plan.md) records the original implementation
and review priorities.

## Effects and delivery

Use [Screen media glitch](screen-glitch.md) to order film, VCR, TV broadcast
and satellite effects. The [screen controls](screen-glitch-controls.md)
list editable parameters for each effect.

- [Video glitch](video-glitch.md) distorts vector geometry and copies it
  recursively. Compare the parameter plates to isolate each change.
- [Film decay](film-decay.md) covers seven families of film materials,
  damage vectors, source sampling and movie adapters.

For editing, sound, frame size, encoding and playback checks, see
[1080p video production](../../workflow/visual/index.md#1080p-video-production).
