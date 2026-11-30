# Building and testing

Back: [izzi](../README.md)

The library target is `izzi::izzi`. The canonical entry points are the
Makefile wrappers:

```sh
make configure          # cmake -S . -B build/cmake -DBUILD_TESTING=ON
make all                # build the library and tests
make clean              # remove compiled artifacts, keeping CMake configuration
make geometry-check     # check the geometry headers, meshes, nets and star surfaces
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
| `make geometry-check` | Compiles the geometry umbrella, its four family headers, the mesh header and both SVG entry points individually. Builds and runs the native catalog test for convex meshes, nets, star surfaces and drawing adapters. |
| `make polyhedral-atlas` | Builds `izzi_polyhedral_atlas` and renders 139 entries into an [offline explorer](../outputs/polyhedral-atlas/index.html), a [39-page vector PDF](../outputs/polyhedral-atlas/polyhedral-atlas.pdf) and an [editable SVG sampler](../outputs/polyhedral-atlas/polyhedral-atlas.svg). |

The atlas writes all three files to `outputs/polyhedral-atlas/`. Set
`POLYHEDRAL_ATLAS_OUTPUT` for a different destination. Both targets accept
`BUILD_DIR`, `BUILD_TYPE` and `CXX`. Set `PYTHON` to the interpreter with
ReportLab installed when building the atlas.

```sh
make geometry-check BUILD_DIR=build/geometry BUILD_TYPE=Release
make polyhedral-atlas BUILD_DIR=build/geometry BUILD_TYPE=Release POLYHEDRAL_ATLAS_OUTPUT=build/atlas-preview
```

The [geometry guide](development/20261129.non_platonic_geometry.md#reproduce-the-examples)
also gives the underlying CMake targets, CTest label and native mesh export.

## Example forms and compositions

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
The `-compact` targets rebuild just the compact PDF from completed evidence;
`-vector` also exports the full vector book. Pilots and selected renderer
invocations validate their requested scope without claiming full coverage.

Native worker compilation requires a C++20 compiler and RapidJSON. Rendering
uses Python with Pillow, Pycairo, PyGObject/librsvg and fontconfig, plus installed
Atkinson Hyperlegible Next Regular and Bold OTF fonts. PDF regression checks
use Poppler tools. Reels additionally require FFmpeg and FFprobe.

See [Example forms and compositions](development/examples-workflows.md)
for selectors, artifact contracts, caching, coverage requirements and direct
export commands. Historical example-generation evidence remains documented
in the [September 21 session](development/sessions/20260921.make_examples_review_1.md).

## Documentation checks and API generation

```sh
make docs-check
make docs-check MERMAID_CLI=/tmp/izzi-documentation-mermaid/node_modules/.bin/mmdc
make docs-api
```

`docs-check` validates local Markdown targets and heading anchors and compares
the three shared SVG diagrams with their source graphs. Missing local media
are inventoried separately. Supplying the pinned Mermaid CLI also renders every
Mermaid block; installation instructions are in [Workflow diagrams](workflows.md#provenance-and-diagram-files).
It does not check external URLs or promise a complete Jekyll anchor emulation.

`docs-api` builds both the main and Screen Glitch references in a temporary
build directory, disables source listings, checks the geometry, portrait and
Screen Glitch entry points, and audits HTML links before replacing `docs/html`. The old tree and
generation logs remain in that build directory. It does not commit or publish.
Use `scripts/publish-public-mirror.sh --dry-run` after committing the intended
source to audit the curated public snapshot; `--push` publishes that snapshot.

## Direct CMake and compiler checks

For the native portrait and banknote targets, see
[Portrait engraving: build and check](portrait.md#build-and-check).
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
