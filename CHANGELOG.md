# Changelog

## Unreleased

- Moved the C++ API from `svg::` to `izzi::`, including graph layout,
  drawing and color. Request Izzi 5 and rebuild all consumers. Header
  names and the CMake target are unchanged. The optional
  `izzi-compat-svg.h` supports the previous spelling during migration.
  [Migration guide](docs/installing.md#migrating-from-izzi-4)

- Added `izzi::color_dyad` and offline RandomA11y foreground lookup for all 554 distinct palette and named colors. `make_randoma11y_pairs` finds additional high-contrast foregrounds across 24-bit RGB. [Color guide](docs/generative/colors/index.md#color-dyads) · [Browse the pairs](docs/generative/colors/dyads.html) · [Ten foregrounds on Asama blue](examples/color-dyads-ten.cc)

- Added checked multi-loop faces, opaque projection with visible edge intervals, and printable nets from directed hinge trees. Overlap errors identify both faces. [C++ guide](docs/generative/geometry.md#header-names-and-call-sites) · [New atlas plates](outputs/polyhedral-atlas/polyhedral-atlas.pdf#page=40)

- Added the Córdoba semicircle grille and Marrakech sixteen-petal rosette, bounded girih, Penrose and Ammann–Beenker patches, and clipping with paired physical-edge signatures on triangular nets. [Study, examples and C++ API](docs/generative/patterns/islamic-geometry.md#accepted-izzi-api)

- Fixed oversized EPUB captions in Okular. The spread-sampler proof records
  both print folds and shows the corrected reader page. The examples gallery
  pairs fifteen SVGs with their C++ sources. [Sampler proof](docs/workflow/visual/tool_publication.md#spread-sampler-proof) · [SVG examples](docs/examples/index.md#as-rendered-svg)

- Added `izzi-geometry.h` for C++ drawings and `izzi-polyhedra.h` for native meshes, duals, and nets. The atlas illustrates 123 convex solids, four regular star polyhedra, and twelve star-prism parameter pairs. [Geometry guide](docs/generative/geometry.md) · [Print atlas](outputs/polyhedral-atlas/polyhedral-atlas.pdf)
- Added fifteen AtkinsonNextEL signage fonts. Outside models a raised face, Incised shades an upright recessed face, and Incised-CCW90 shades the quarter-turned mounting. Each family spans five solar hours. [Fonts, specimens and build instructions](docs/workflow/visual/tool_shadow_type.md)
- Added indexed cuts, compound eccentric curves, routed braids and relief ruling to the guilloche scene API. Plate paint now supports paper reserves and spatial ink transitions. Eight editable scenes demonstrate the controls on a layered 22 × 17 inch comparison sheet. [Authoring guide and examples](docs/generative/patterns/guilloche-expanded-field.md)
- Added public noon specimens for all three signage families and a documentation release check for Make commands and the installed C++ examples. [Compare the specimens](docs/workflow/visual/tool_shadow_type.md#compare-the-noon-shadows)
- Consolidated the API reference into one Doxygen build. It checks warnings and member links, including [Screen Glitch](docs/html/namespaceizzi_1_1screen__glitch.html), before installation. [Run the checks](docs/building.md#documentation-checks-and-api-generation)

## v4.20261116 — 2026-11-16

This release brings together the native graphics, media, print and workflow
development since `v3.20260816`. It is the first published GitHub release
after `v2.20260812`; the two v3 versions were distributed as Git tags.

### Native engraving and generative graphics

- Added an installed C++20 [portrait engraving API](docs/generative/raster_transformations.md#portrait-engraving): prepare
  photograph fields, resolve physical vector marks and emit SVG. Banknote
  controls include dot/line/crosshatch allocation, contours, tensor flow,
  contrast and maximum line width.
- Added [portrait and print edition workflows](docs/workflow/visual/tool_portrait_print.md)
  for anniversary currency and whole-photo holiday cards, including isolated
  candidate directories, dependency preflight, deterministic replay, galleries,
  600 dpi PNG and print PDF exports.
- Expanded [generative patterns](docs/generative/patterns/index.md) with guilloche
  enrichment, botanical and reef forms grouped as Organica, arabesque,
  muqarnas, optical treatments and lenticular interlacing/calibration.
- Added [edge-tension cubic bundles](docs/generative/patterns/edge_tension.md),
  expanded moiré and surface-tension fields, Dutch security-panel/medallion
  reconstructions, and an accompanying script font.
- Added deterministic keyframes and route-derived framing, reference-motion
  studies, and expanded danmaku text motion.

### Screen media and animation

- Added the unified [Screen Glitch composition API](docs/generative/movement/screen-glitch.md)
  and strict JSON authoring for ordered film, VCR, TV-broadcast, satellite,
  receiver, buffering and CRT stages, with explicit seeds, clocks, source
  history, resource limits and receipts.
- Added [film decay](docs/generative/movement/film-decay.md) and
  [video glitch](docs/generative/movement/video-glitch.md) engines, native
  controls and parameter studies, plus FFmpeg production adapters.
- Added compact guilloche and moiré reel workflows, media-cut derivation with
  [Supercut](docs/workflow/visual/supercut.md), rotation/retiming utilities and documented
  distributed rendering and delivery checks.
- Documented the [MOSS appearance-to-local-animation workflow](docs/workflow/visual/tool_moss_local.md),
  including pinned appearance provenance, saved poses/masks, deterministic CPU
  replay, restart boundaries and full-episode review.

### Visualization and reproducible examples

- Expanded line graphs with axis annotations, decimated ticks, dashed secondary
  series and tooltip markers; corrected constant/nonzero domains and
  single-point rendering.
- Added categorical bars, adaptive histograms, paired-triangle count/share
  matrices, GeoJSON examples and richer swarm-metadata Kusama/chord views.
- Split [native form studies and authored compositions](docs/examples/workflows.md)
  into independent workflows with pilot/selected/full scopes, native catalog
  discovery, parameter and crossover coverage, source fingerprints and export
  receipts. Each produces HTML/SVG/PNG books, compact/vector PDFs and reels.
- Added canonical native review descriptors and source-ownership checks across
  registered graphics and media families.
- Fixed GCC/Clang build failures from a narrowing viewport initializer and
  misleading indentation in the video-glitch XML escape helper.
- Moved the six committed Fuller reference/example assets into
  `resources.static/`, preserving their content and documentation links while
  restoring the host-local resource split.

### Publication, audio and text

- Added [manifest-driven publication tools](docs/workflow/visual/tool_publication.md)
  for portrait, landscape-facing and full-bleed A4 interiors, reflowable EPUB,
  mobile PDFs, retailer ebook covers and typographic print-cover masters.
  Includes source hashes, explicit color profiles, layout checks, EPUBCheck
  integration and page/reader previews.
- Added [local audio/video transcription](docs/workflow/audio/tool_transcribe_audio.md)
  with an explicit Whisper model, stream/channel/excerpt selection, retained
  raw hypotheses, timestamped TXT/Markdown/JSON/SRT/VTT and hash-bound reruns.
- Added [DOCX word title videos](docs/workflow/visual/tool_docx_word_titles.md),
  paragraph clips, layered review reels and vertical Instagram derivatives.
- Added [transcription enrichment](docs/workflow/audio/transcription-enrichment.md)
  for reviewed transcripts to Final Draft, Fountain and PDF, plus project-specific
  speech, voice audition and redubbing workflows.

### Documentation and upgrading

- Reorganized navigation into sibling General, Visual and Audio workflow
  groups. [Using](docs/using.md) describes every workflow's scope and links to
  detailed task guides, examples and production records.
- Refreshed generated Doxygen references, added a focused Screen Glitch
  reference, and added Markdown path/anchor and shared-diagram checks.
- Refreshed the canonical source inventory for 80 installed headers and nine
  include fragments. Font reproducibility checks retain exact artifact
  comparisons while validating runtime provenance separately; native catalog
  checks allow enough time for the complete Debug study grid.
- Aligned CMake's dense screen renderer with the production worker's `-O2`
  in GNU/Clang Debug builds, retaining debug symbols and assertions so the
  complete pixel-control checks can finish within their existing time limit.
- Updated the CMake package to `4.20261116`. Consumers should request
  `find_package(izzi 4 CONFIG REQUIRED)` and link `izzi::izzi`; the package
  retains `SameMajorVersion` compatibility. Schema versions remain independent.
- Users upgrading from the last published v2 release also receive the v3
  typography and color changes documented below: Atkinson Hyperlegible
  defaults, explicit color seeding, deterministic bands and constexpr modules.
- This is a source release. Optional production tools have additional media,
  model, font and Python dependencies; generated project deliveries and private
  source assets are not attached. Physical print proofing and production-specific
  human review remain separate from automated verification.

## v3.20260816 — 2026-08-16

### Added

- Guilloche vocabulary: `pattern_class` and `pattern_family` enums;
  `radial_ray_spec`, `harmonic_wave_spec`, `fish_scale_spec`,
  `barleycorn_spec`, `vignette_spec`, `medallion_spec`,
  `multicolor_line_spec`, and `flinque_overlay_spec`; new
  `composition_kind` values (`sunburst`, `fish_scale_field`,
  `barleycorn_field`, `band_guilloche`, `medallion`, `vignette`,
  `multicolor_line`, `flinque`); primitive-only shape rendering via
  `resolved_shape_kind`; recursive medallion insets; and a graph-layer
  composite mode via `graph_composite_spec`.
- JSON authoring: optional top-level `pattern {class, family}` enums.
- `examples/guilloche-capability-plates.cc` and `make
  guilloche-capability-review` generate 27 parameter-space plates; portal
  family `generation-guilloche-20260816`.

### Notes

- `make guilloche-check` now covers 23 tests, including the capability
  generator.
- Public header count unchanged (43).

## v3.20260815 — 2026-08-15

New major version after `v2.20260812`.

### Breaking changes

- Default typography converged to Atkinson Hyperlegible
  (`k::default_typo`); legacy faces remain available as named constants.
- Color family: `active_spectrum(sortbyhuep)` signature removed; RNG
  seeding is explicit (`color_default_seed`); `band_model {rgb, hsv}`;
  `color_band_cache` replaces `next_in_color_band`; palette tables and the
  enum→RGB map are constexpr data modules.
- Generation-baseline bytes change for every example that renders text
  (font-family) and for the color family (deterministic bands,
  linear-light sRGB interpolation).

### Added

- `generation_color` surface: `docs/generative/colors/`, portal
  `palette-20260814-index`.
- `generation_movement` surface: `izzi-svg-movement.h` (`movement_document`,
  `sample_path`/`sample_segment`, `izzi.movement/1`),
  `scripts/extract-movement.py`, portal `generation-movement-20260814`.
- `generation_visualization` surface: `izzi-svg-visualization.h`
  (grid/table/line/chord/kusama emitters, `izzi.visualization/1`),
  `build-alpha60-visualizations.py`, `generate-alpha60-includes.mjs`,
  WebAssembly driver (`src.wasm/`), portal
  `generation-visualization-20260814`.
- Subtitle/OCR pipeline (`scripts/build-subtitles.py`); local
  full-resolution proof index (`scripts/proof-local-outputs.py`).
- Public header count: 43 (was 42); package contract updated.

### Notes

- Generation-baseline candidates regenerated (0 varied); promotion stays
  gated on human review.
- Alpha60 producer migration is a separate project; the alpha60-results site
  `_includes` are now izzi-generated (cold cutover).
