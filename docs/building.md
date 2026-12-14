# Building and testing

[Manual](../index.md)

Link the CMake target `izzi::izzi`. In C++, qualify library names with
`izzi::`, as in `izzi::svg_element`. The Makefile provides these wrappers.

```sh
make configure          # cmake -S . -B build/cmake -DBUILD_TESTING=ON
make all                # build the library and tests
make clean              # remove compiled artifacts, keeping CMake configuration
make geometry-check     # check geometry headers, meshes, nets, star surfaces and triangle fills
make examples-triangles # generate and verify three plates and twelve triangle title cards
make polyhedral-atlas   # render the interactive atlas, vector PDF and SVG sampler
make examples-forms     # validate native forms and controls; export a study book
make examples-composition # validate authored scenes; export a composition book
make check              # full suite: migration contract CANONICAL-READY,
                        # package contract, generation, and family gates
```

## `make all`

`make all` is the default target, so plain `make` has the same effect. It first
configures `BUILD_DIR` with CMake and then builds every target in CMake's default
build graph. The default values are:

```text
BUILD_DIR=build/cmake
BUILD_TYPE=Debug
CXX=c++
```

Override them on the command line when a separate build tree or compiler is
needed, for example:

```sh
make all BUILD_DIR=build/clang BUILD_TYPE=Release CXX=clang++
```

This target compiles the registered tests and examples but does not execute the
test suite. Use `make check` when test execution is required.

## `make clean`

`make clean` uses `BUILD_DIR` (default: `build/cmake`) and does nothing if
that directory has not been configured. For example, `make clean
BUILD_DIR=build/clang` cleans the Clang build. It delegates to CMake's `clean`
target, removing compiler and linker outputs while preserving CMake's cache and
other configuration files, so the tree can be rebuilt without reconfiguration.

## Polyhedra and geometry forms

Run these targets from the source checkout with Make, CMake, a C++20 compiler
and Python 3. Atlas publication also uses the Python `reportlab` package.

| Make target | What it does |
| --- | --- |
| `make geometry-check` | Compiles the geometry headers individually and tests convex meshes, automatic and supplied nets, crossing faces, edge visibility, triangle fills and their SVG examples. |
| `make examples-triangles` | Verifies the geometry, three SVG plates and twelve illustrated title cards. Browse the counts and sampled settings at `$(BUILD_DIR)/triangle-examples/index.html`. [Recipes and controls](generative/patterns/radial.md#triangle-fills) |
| `make wave-check` | Builds the beach plate and eight parameter studies and checks geometry, movement and public headers. [Wave family](generative/patterns/wave.md) · [Study inputs and examples](generative/patterns/wave-beach-features.md#parameter-studies) |
| `make polyhedral-atlas` | Builds `izzi_polyhedral_atlas` and renders 139 entries into an [offline explorer](../outputs/polyhedral-atlas/index.html), a [41-page vector PDF](../outputs/polyhedral-atlas/polyhedral-atlas.pdf) and an [editable SVG sampler](../outputs/polyhedral-atlas/polyhedral-atlas.svg). |

The atlas writes all three files to `outputs/polyhedral-atlas/`. Set
`POLYHEDRAL_ATLAS_OUTPUT` for a different destination. These targets accept
`BUILD_DIR`, `BUILD_TYPE` and `CXX`. Set `PYTHON` to the interpreter with
ReportLab installed when building the atlas.

```sh
make geometry-check BUILD_DIR=build/geometry BUILD_TYPE=Release
make polyhedral-atlas BUILD_DIR=build/geometry BUILD_TYPE=Release POLYHEDRAL_ATLAS_OUTPUT=build/atlas-preview
```

The [geometry guide](generative/geometry.md#reproduce-the-examples)
also gives the underlying CMake targets, CTest label and native mesh export.

## Example forms and compositions

`make examples` builds both books through `examples-forms` and
`examples-composition` and tests the triangle plates and title cards through `examples-triangles`.
Each target can also run on its own.

`make examples-forms` builds native baselines, parameter comparisons and
temporal studies. `make examples-composition` builds authored wild scenes and
two- and three-family crossovers. Each command runs its own strict checks and
exports an independent HTML/SVG/PNG book plus a dated compact PDF.
Neither command invokes the other.

Evidence lives in `build/examples-study` and `build/examples-composition`.
Compact PDFs are named `outputs/izzi-examples-YYYY-MM-DD-study.compact.pdf` and
`outputs/izzi-examples-YYYY-MM-DD-composition.compact.pdf`. Each has its own
coverage, source fingerprints, plate manifest and export receipts.

```sh
make examples-forms-pilot
make examples-composition-pilot
make examples-forms EXAMPLES_STUDY_JOBS=2
make examples-composition EXAMPLES_COMPOSITION_JOBS=2
make examples-forms-vector
make examples-composition-vector
make examples-forms-reels
make examples-composition-reels
```

Override the `EXAMPLES_STUDY_` or `EXAMPLES_COMPOSITION_` variables for output
directories, PDF paths, process counts, scratch space and reel destinations.
`make examples-forms-compact` and `make examples-composition-compact` rebuild
the compact PDFs from completed evidence. The vector targets also export the
full vector books. Pilots and selected renderer
invocations validate their requested scope without claiming full coverage.

Native worker compilation requires a C++20 compiler and RapidJSON. Rendering
uses Python with Pillow, Pycairo, PyGObject/librsvg and fontconfig, plus installed
Atkinson Hyperlegible Next Regular and Bold OTF fonts. PDF regression checks
use Poppler tools. Reels additionally require FFmpeg and FFprobe.

See [Example forms and compositions](examples/workflows.md)
for selectors, artifact contracts, caching, coverage requirements and direct
export commands. Historical example-generation evidence remains documented
in the [September 21 session](development/sessions/20260921.make_examples_review_1.md).

## Engraving, shadow type and publication

| Make target | Inputs, outputs and checks |
| --- | --- |
| `make guilloche-expanded-field` | Compiles the C++ scene renderer and produces the layered 22 × 17 inch SVG, 600 dpi PNG, swatches and resolved recipes in `outputs/guilloche-expanded-field/`. Set `GUILLOCHE_EXPANDED_OUTPUT` to redirect them. [Scene authoring and proof checks](generative/patterns/guilloche-expanded-field.md#render-a-sheet-or-a-single-example) |
| `make type-experiment-shadow-v1`, `make check-type-experiment-shadow-v1` | Builds and checks the five Outside fonts. Both recipes use `TYPE_SHADOW_OUTPUT`. |
| `make type-experiment-shadow-v2`, `make check-type-experiment-shadow-v2` | Builds and checks the upright Incised fonts and their shaded areas. Both use `TYPE_SHADOW_V2_OUTPUT`. |
| `make type-experiment-shadow-v3`, `make check-type-experiment-shadow-v3` | Builds and checks the Incised-CCW90 mounting. Both use `TYPE_SHADOW_V3_OUTPUT`. [Font dependencies, specimens and print scale](workflow/visual/tool_shadow_type.md#rebuild-and-verify) |
| `make check-publication-unit` | Runs the Python admission and page-geometry tests with temporary fixtures. |
| `make check-publication-integration` | Builds and validates sample packages with the PDF tools, Java and EPUBCheck. Pass `EPUBCHECK_JAR` as the path to the installed jar. |
| `make examples-publication` | Builds the portrait A4 sampler, reflowable EPUB, mobile PDF and review renders. `PUBLICATION_OUTPUT` defaults to `outputs/publication-example`. |
| `make examples-publication-landscape` | Builds the landscape sampler with artwork facing its legend. `PUBLICATION_LANDSCAPE_OUTPUT` defaults to `outputs/publication-example-landscape`. |
| `make examples-publication-spread` | Builds the full-bleed portrait spread sampler. `PUBLICATION_SPREAD_OUTPUT` defaults to `outputs/publication-spread-example`. |

The three publication examples require the same `EPUBCHECK_JAR` and Python
publishing environment as the integration test. Set `PYTHON` to its interpreter.
Each layout has its own output directory and validation receipt. [Publication dependencies](dependencies.md#publication-production-november-2026) · [Example inputs and deliverables](../examples/publication/README.md)

## Documentation checks and API generation

```sh
make docs-check
make docs-check MERMAID_CLI=/tmp/izzi-documentation-mermaid/node_modules/.bin/mmdc
make docs-release-check
make docs-doxygen
make docs-api
make docs-pdf
```

`docs-check` follows links from the [manual home](../index.md) to every
documentation page and checks the route back. Link a new guide from its
subject index. For dated notes, add a link under the appropriate month in
the [session archive](development/sessions/index.md). Put a Manual link
and any parent links directly below the page title.

The check also validates Markdown targets and heading anchors and compares
the three shared SVG diagrams with their source graphs. Missing local media
are inventoried separately. Supplying the pinned Mermaid CLI also renders every
Mermaid block; installation instructions are in [Workflow diagrams](workflow/index.md#provenance-and-diagram-files).
It does not check external URLs or promise a complete Jekyll anchor emulation.

`make docs-release-check` runs the documentation release tests with GNU Make,
CMake, Python 3 and the selected C++20 compiler. These tests also run in the
ordinary `make check` suite and under each compiler in `make check-compilers`.

- **PDF fixtures.** With the [PDF dependencies](dependencies.md#pdf-manual)
  installed, the tests export a small manual, check its links and exercise
  failure recovery. The full manual is built only on request.
- **Make commands.** The check reads GNU Make’s expanded top-level rules and
  compares the named goals with the commands printed in this guide. An added
  goal needs a command here. A rename reports both the missing command and the
  obsolete name. Put each invocation in an inline code span or a shell block.
  The inventory works in a source archive without Git history.
- **Palette counts.** The check instantiates `spectrum<K>()` for each `palette_kind`
  and compares the table size before its trailing sentinel with the corresponding
  row in the color guide. It also verifies the [dyad palette](generative/colors/index.md#color-dyads)
  against every palette slot and named color, recomputes contrast offline and
  checks the generated C++ rows and browser copy against the saved JSON.
  A count mismatch reports the tag, line and expected count.
  [Palette catalogue](generative/colors/index.md#choose-a-palette)
- **Installed C++ examples.** The check runs the installation guide's shell
  walkthrough and verifies that its cube program found the documented prefix.
  It also installs the Development component in a
  temporary prefix, moves it and builds a separate CMake consumer linked to
  `izzi::izzi`. It compiles and runs every standalone C++ program in the
  [Forms](generative/forms.md), [Color](generative/colors/index.md),
  [Color API](generative/colors/color.md), [Raster Transformations](generative/raster_transformations.md),
  [Type](generative/type.md), [roulette](generative/patterns/roulette.md),
  [harmonograph](generative/patterns/harmonograph.md), geometry and
  expanded-field guides. Each program supplies its own `main`. To exclude
  a declaration or an excerpt that needs caller inputs, put
  `<!-- docs-example: fragment -->` directly above its fence. Use
  `<!-- docs-example: proposal -->` for a proposed interface.
  A compiler diagnostic identifies the guide and line. Use `BUILD_DIR` and
  `CXX` to repeat the check with a second compiler.
  [Installation walkthrough](installing.md) · [Geometry example](generative/geometry.md#header-names-and-call-sites) · [Engraving examples](generative/patterns/guilloche-expanded-field.md#native-geometry)
- **Public examples.** The mirror check requires a drawing and its C++
  source on every gallery row. It parses the SVG to check local image, poster
  and video references in the published tree. [Rendered examples](examples/index.md#as-rendered-svg)

`make docs-doxygen` runs Doxygen once with `docs/izzi.doxygen` in a temporary
build directory. The build checks startup diagnostics and the warning log,
then verifies the geometry, engraving, guilloche, portrait and tiling pages.
It follows member links for palette selection, chart and movement JSON,
histograms, triangle projection, tiling, rotated text and SVG images.
For [Screen Glitch](html/namespaceizzi_1_1screen__glitch.html), it checks
composition planning, JSON output and all four receiver overloads.

The build audits HTML links before replacing `docs/html`. The receipt,
logs and previous tree remain in the build directory. The API landing page
links to the published manual, and header pages show paths relative to the
project.

`make docs-api` remains an alias for `make docs-doxygen`. Both commands
use the working tree, including edits to headers and the README. Put the
desired Doxygen executable on `PATH`. See [dependencies](dependencies.md#geometry-guilloche-and-signage).

Use `scripts/publish-public-mirror.sh --dry-run` after committing the intended
source to audit the curated public snapshot. The publisher checks the three
embedded noon specimens along with the other public links. Use `--push` to
publish the audited snapshot.

After deployment, compare the [manual home](../index.md#documentation)
with the audited snapshot. Follow all eight family links. Check the
section headings, example links and illustrations against the same source
revision. On the [composition page](composition/index.md), follow a section link
and compare both offset studies. In the [SVG gallery](examples/index.md#as-rendered-svg),
open the drawing and the C++ source for each row. These checks catch stale
pages and differences in rendered heading IDs that a file check can miss.

## PDF manual

Run these commands from the repository root. The first installs the
diagram renderer locally for a machine with Chrome or Chromium.
Skip it if `mmdc` is on `PATH`. Check the [PDF dependencies](dependencies.md#pdf-manual)
before building.

```sh
PUPPETEER_SKIP_DOWNLOAD=1 npm install --prefix build/docs-tools --ignore-scripts @mermaid-js/mermaid-cli@11.16.0
make docs-pdf
```

Open `outputs/izzi-manual.pdf`. Page one comes from the root
[`index.md`](../index.md). Follow the linked contents or bookmarks to
the guides, galleries, project notes, session archive and C++ reference.
The book uses static illustrations for interactive material. It links to
public pages for the controls. Optional local production artifacts may
be unavailable on another machine.

To choose a different file or Mermaid executable, use the overrides below.

```sh
make docs-pdf DOCS_PDF=outputs/izzi-review.pdf
make docs-pdf MERMAID_CLI=/tmp/izzi-documentation-mermaid/node_modules/.bin/mmdc
```

`docs-pdf` first runs `docs-doxygen`, so it can change tracked files in
`docs/html/`. In one invocation, even `make -j4 docs-api docs-doxygen docs-pdf`
builds that reference just once. Both builds use local sources and leave
publication to the caller.

The PDF builder checks the source links and the finished book before
replacing the previous PDF. Inspect `build/cmake/docs-pdf/receipt.json`
for chapter pages, input hashes and checks. Set `DOCS_PDF_BUILD_DIR`
to move this work directory. If a link or figure fails, correct the
reported source and rerun the target. A failed PDF export leaves a
successful API refresh in place.

Allow several minutes for the full book. The [December 13 build](development/sessions/20261213.documentation_review_7_make_rules.md#implementation-and-verification)
produced about 3,000 pages. Confirm the page count, inspect the fonts
and preview the opening pages with Poppler.

```sh
pdfinfo outputs/izzi-manual.pdf
pdffonts outputs/izzi-manual.pdf
pdftotext -f 1 -l 2 outputs/izzi-manual.pdf -
pdftoppm -f 1 -l 2 -scale-to 1200 -png outputs/izzi-manual.pdf build/cmake/docs-pdf/opening
```

## Direct CMake and compiler checks

For the native portrait engraving targets, see
[Portrait engraving: build and check](generative/raster_transformations.md#build-and-check).
Photograph-based edition exports have separate adapter dependencies and
reproduction commands; they are not covered by the generic form/composition
books alone.

Configure an out-of-tree build directly:

```sh
cmake -S . -B build/local -G Ninja -DCMAKE_CXX_COMPILER=c++ -DBUILD_TESTING=ON
cmake --build build/local
```

Run the full suite under both GCC and Clang:

```sh
make check-compilers
```

`make check` is expected to pass cleanly on the current tree. The Milestone 0
baseline (`docs/development/sessions/20260808.milestone_0_baseline.md`) is a historical record
of the migration-era known failures, retained for provenance only. See
[`CONTRIBUTING.md`](../CONTRIBUTING.md) for focused tests, family gates
(`color-check`, `movement-check`, `visualization-check`), and visual
candidate generation.

## Additional Make targets

Choose the row for the work you want to reproduce. Review commands generally
write media to the checkout. The corresponding check or verify command names
the evidence it exercises in its output.

| Build and release task | Commands |
| --- | --- |
| Run the suite with one compiler | `make check-gcc` · `make check-clang` |
| Check the header migration inventory or test installed and build-tree packages | `make check-prefixes` · `make check-install` |
| Check tracked files and the resource split, or exercise the resource adapters | `make check-tracked-secrets` · `make resources-check` · `make resources-smoke` |
| Generate and compare visual fidelity evidence | `make visual-fidelity` · `make visual-fidelity-candidate` · `make visual-fidelity-compare` |
| Create a plan under [development projects](development/index.md#projects) | `make plan-scaffold PRODUCT=short NAME=sample CONCEPT="one-line concept"` · `make plan-vertical-scaffold NAME=sample CONCEPT="one-line concept"` |

| Drawing and motion study | Commands |
| --- | --- |
| Color, movement and visualization controls and review plates | `make color-check` · `make color-review` · `make movement-check` · `make movement-review` · `make visualization-check` · `make visualization-review` |
| Two-shot portrait master and screening copy | `make portrait-delivery-check` uses Python, FFmpeg and ffprobe. [Edit and output files](workflow/visual/index.md#try-the-portrait-edit) |
| Video glitch plates, supercut assembly, and voice selection | `make video-glitch-check` · `make video-glitch-review` · `make supercut-check` · `make voice-selection-check` · `make voice-selection-verify` |
| Edge tension native checks, gallery plates and selected-form PDF study | `make edge-tension-check` · `make edge-tension-plates` · `make edge-tension-study` |
| Guilloche native suite, enrichment plates, capability and latent-image studies | `make guilloche-check` · `make guilloche-enrichment-review` · `make guilloche-capability-review` · `make guilloche-latent-review` |
| Guilloche editions and transitions | `make guilloche-review` · `make guilloche-transitions-review` · `make guilloche-v3-review` · `make guilloche-v3-wild-motion-review` |
| Guilloche v4, repeatability and the current review round | `make guilloche-v4-review` · `make guilloche-v4-verify` · `make guilloche-v4-determinism` · `make guilloche-current-review` · `make guilloche-current-verify` |
| Dutch engraving plates and checks by stage | `make guilloche-dutch-review` · `make guilloche-dutch-check` · `make guilloche-dutch-stage5-review` · `make guilloche-dutch-stage5-check` · `make guilloche-dutch-stage6-review` · `make guilloche-dutch-stage6-check` · `make guilloche-dutch-stage7-review` · `make guilloche-dutch-stage7-check` |
| Moiré, surface tension and the combined pattern review | `make moire-v1-review` · `make moire-v1-verify` · `make surface-tension-v1-review` · `make surface-tension-v1-verify` · `make pattern-review` · `make pattern-review-verify` |
| Interference motion, independent regeneration and the expanded studies | `make interference-motion-review` · `make interference-motion-verify` · `make interference-motion-determinism` · `make interference-expanded-review` · `make interference-expanded-verify` |
| 3D, 4D and combined synthesis rounds | `make synthesis-3d-review` · `make synthesis-3d-verify` · `make synthesis-4d-review` · `make synthesis-4d-verify` · `make synthesis-review` · `make synthesis-review-verify` |
| Danmaku wind, original study and stages 2–3 | `make danmaku-wind-review` · `make danmaku-wind-verify` · `make danmaku-wind-stage-2-review` · `make danmaku-wind-stage-2-verify` · `make danmaku-wind-stage-3-review` · `make danmaku-wind-stage-3-verify` |
| Danmaku wind, stages 4–6 | `make danmaku-wind-stage-4-review` · `make danmaku-wind-stage-4-verify` · `make danmaku-wind-stage-5-review` · `make danmaku-wind-stage-5-verify` · `make danmaku-wind-stage-6-review` · `make danmaku-wind-stage-6-verify` |
| Seed-image intake and wild-motion episodes | `make seed-image-stage0-review` · `make seed-image-stage0-verify` · `make wild-motion-episodes-review` · `make wild-motion-episodes-verify` |
| Assemble and verify the visual review or combined generative pass | `make visual-review-assemble` · `make visual-review-verify` · `make generative-review-pass` · `make generative-review-pass-verify` |
| Render the generation families or capture the reference-image set | `make generation-families-review` · `make generation-snapshot` |
