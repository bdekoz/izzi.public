# Changelog

## v5.20261213 — 2026-12-13

Izzi 5 brings drawing, geometry, color and graph layout into one C++
namespace. You can now build a solid, unfold it for print and trace a
pattern across its faces using the same mesh. The [polyhedral atlas](outputs/polyhedral-atlas/index.html)
lets you rotate a model beside its flat net or face diagram.

### Upgrading from Izzi 4

**The namespace change breaks binary compatibility.** Request
`find_package(izzi 5 CONFIG REQUIRED)`, change the leading `svg::` to
`izzi::` and rebuild every object and library that uses Izzi types.
For example, `svg::graph::graph_document` becomes `izzi::graph::graph_document`.
Keep your existing public headers, C++20 settings and `izzi::izzi` CMake target.

If a dependency still uses `svg::`, include `<izzi-compat-svg.h>` before
that dependency while you migrate. The alias only changes the spelling.
Regular headers leave the global name `svg` available to your program.
[Migration guide](docs/installing.md#migrating-from-izzi-4)

### Geometry and patterns

- [Build and unfold polyhedra](docs/generative/geometry.md#header-names-and-call-sites)
  with `izzi-geometry.h` and `izzi-polyhedra.h`. Construct duals from native
  meshes. The [41-page atlas](outputs/polyhedral-atlas/polyhedral-atlas.pdf)
  covers 123 convex solids, four regular star polyhedra and twelve star-prism
  parameter pairs. Opaque projection handles faces with multiple loops and
  draws the visible parts of edges. Supply a [fold tree](docs/generative/geometry.md#supplying-a-fold-tree)
  to choose the hinges of a printable net. Overlap errors identify both faces.
- [Project triangle fills](docs/generative/patterns/radial.md#triangle-fills)
  onto a drawing or clip girih, Penrose and Ammann–Beenker patches to a
  triangular net. Compare both copies of a cut edge to see where the pattern
  will meet after folding. The [tiling examples](docs/generative/patterns/islamic-geometry.md#accepted-izzi-api)
  also introduce the Córdoba semicircle grille and Marrakech sixteen-petal rosette.
- [Wave](docs/generative/patterns/wave.md) pairs Hamonshū water motifs with
  eight new beach features, including cusps, rills and ripple marks.
  The [saguaro study](docs/generative/patterns/saguaro-growth.md) follows
  ordinary and crested plants from 30 to 300 years in color and engraved line.

### Color and charts

- Look up a foreground offline for any of **554 distinct palette and named
  colors** with `izzi::make_randoma11y_pair`. The new [`izzi::color_dyad`](docs/generative/colors/index.md#color-dyads)
  holds both paints. Each saved pair reaches at least 4.5:1 contrast in
  opaque sRGB. `izzi::make_randoma11y_pairs` searches 24-bit RGB for more
  choices. [Browse the pairs](docs/generative/colors/dyads.html)
  or try [ten foregrounds on Asama blue](examples/color-dyads-ten.cc).
- When several lines end together, the [Kusama title picker](docs/generative/visualization/kusama-and-chord.md#interactive-title-picker)
  spreads their labels around the selection. Choose a series with a mouse,
  touch or keyboard.
- [Chart JSON](docs/generative/visualization/visualization.md#examples-and-checks)
  now preserves secondary series, table cells, grid columns, axis settings,
  markers and weekend spans on a round trip. The native and WebAssembly
  renderers share the same reader.

### Engraving, type and publishing

- The [guilloche scene API](docs/generative/patterns/guilloche-expanded-field.md)
  adds indexed cuts, compound eccentric curves, routed braids and relief
  ruling. Leave areas of paper unprinted or move an ink transition without
  moving the lines. Eight editable scenes accompany a 22 × 17 inch comparison sheet.
- The [portrait renderer](docs/generative/raster_transformations.md#renderer-revisions)
  now groups stipples, contour rows and tapered cuts under
  `engraving-stipple-hatch/1`, `/2` and `/3`. Earlier recipe IDs and C++
  factories still reproduce saved work.
- Fifteen AtkinsonNextEL signage fonts model raised, recessed and
  quarter-turned recessed letters at five solar hours. [Compare the noon shadows](docs/workflow/visual/tool_shadow_type.md#compare-the-noon-shadows)
  on the same letters in all three mountings.
- Fixed oversized EPUB captions in Okular. The [spread sampler](docs/workflow/visual/tool_publication.md#spread-sampler-proof)
  shows the corrected reader page and both print folds.
- The [vertical video tool](docs/workflow/visual/video-short-forms.md)
  stacks three or four cameras in a 1080 × 1920 frame. It preserves the
  original audio tracks in the master and writes an MP4 for delivery.

### Manual and examples

- Follow a form from placement to repetition and revision in
  [Combinatorics & Composition](docs/composition/index.md). The
  [examples gallery](docs/examples/index.md#as-rendered-svg) pairs 15 SVGs
  with their C++ sources.
- Fixed duplicate image references in the [compact example books](docs/examples/workflows.md#reading-and-exporting-the-books)
  when several cells show the same frame. The crops retain their original pixels.
- `make docs-doxygen` builds one API reference, including [Screen Glitch](docs/html/namespaceizzi_1_1screen__glitch.html).
  `make docs-pdf` builds a [searchable manual](docs/building.md#pdf-manual)
  with links and bookmarks. The [documentation release checks](docs/building.md#documentation-checks-and-api-generation)
  verify the documented Make commands and compile the examples against a
  relocated installation.

[Release checks and rebuilt editions](docs/development/sessions/20261213.release.md)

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
