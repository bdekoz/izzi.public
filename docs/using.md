# Using

[Manual](../index.md)

Choose the result you need. The [Visual](#visual) and [Audio](#audio)
sections point to commands, working examples and checks for each route.

## General

Start with [Workflows](workflow/index.md) to choose a compute host. The
[production loop](workflow/index.md#workflow) takes a project from its first
plan through pilot and release. Check the [review gates](workflow/index.md#stage-gates)
before committing resources to a new render.

## Visual

The [visual guide](workflow/visual/index.md) covers setup, production and review.

### Graphics

- **Draw an SVG.** Pick a [form](generative/forms.md), [pattern](generative/patterns/index.md) or [color](generative/colors/index.md). For measured data, start with [visualization](generative/visualization/index.md).
- **Build a solid or unfold a net.** Look up the [geometry headers](generative/geometry.md#header-names-and-call-sites) and compare the [interactive](../outputs/polyhedral-atlas/index.html) and [print](../outputs/polyhedral-atlas/polyhedral-atlas.pdf) atlases.
- **Compare variations.** Choose [one form or scene](examples/workflows.md#individual-forms-and-scenes), then [build the example books](building.md#example-forms-and-compositions).

### Motion and video

- **Animate a drawing.** Choose a [camera or layer path](generative/movement/index.md), then [prove and encode a 1080p edit](workflow/visual/index.md#1080p-video-production).
- **Simulate signal damage.** Start with the [C++ example](../examples/screen-glitch/main.cc), then combine [film decay](generative/movement/film-decay.md) and [video glitch](generative/movement/video-glitch.md).
- **Edit existing footage.** [Cut a review clip](workflow/visual/supercut.md#supercut-usage) or [convert a gallery recording to a vertical short](workflow/visual/video-short-forms.md).

### Print and publication

Choose [an engraving method](generative/patterns/index.md#native-guilloche-patterns)
or [turn a photograph into a portrait](generative/raster_transformations.md#portrait-engraving).
For editions, signage, paper proofs, print books and ebooks, follow
[Print and publication](workflow/visual/index.md#print-and-publication).

## Audio

Use the [audio guide](workflow/audio/index.md) to prepare a source, set render
defaults and review timing.

### Speech and voices

[Compare synthetic voices and record each participant’s selection](workflow/audio/human_voice_selection.md)
before redubbing. For new speech from text, see [Higgs](workflow/audio/tool_higgs.md).

### Transcription

[Transcribe audio or video](workflow/audio/tool_transcribe_audio.md) to timestamped
text and subtitles. Review the words and speaker turns before
[formatting the transcript as a screenplay](workflow/audio/transcription-enrichment.md).

## Setup and reference

[Install Izzi](installing.md) · [Build and test](building.md) · [C++ reference](html/index.html) · [Development records](development/index.md)
