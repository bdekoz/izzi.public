# izzi

Izzi is a header-only C++20 library for constructing geometry, composing
patterns and data graphics, and drawing them in [SVG](https://www.w3.org/TR/SVG2/).

## Install and try it

Start with the [prerequisites](docs/prerequisites.md) and the
[installation walkthrough](docs/installing.md). The walkthrough installs
the headers and schemas in a local prefix, builds a separate CMake consumer
linked to the CMake target `izzi::izzi` and prints `Cube has 6 faces`.

Izzi 5 puts drawing, geometry and graph APIs under one C++ namespace.
Use `izzi::svg_element` for a drawing and `izzi::graph::graph_document`
for a graph. [Migrate a version 4 program](docs/installing.md#migrating-from-izzi-4).

For a first drawing, [plot three points and draw a tetrahedron](docs/generative/forms.md#from-three-points-to-a-solid).
The [examples gallery](docs/examples/index.md) pairs finished SVGs with
the C++ programs that made them.

## Find a guide

- The [manual](index.md#documentation) introduces the eight generative
  families, the [API reference](docs/html/index.html) and production workflows.
- [Combinatorics & Composition](docs/composition/index.md) follows a form from
  its first placement through repetition, combinations and revision.
- [Building and testing](docs/building.md) lists targets for the library,
  examples and release checks. [Using Izzi](docs/using.md) describes the
  visual and audio workflows.
- [Development](docs/development/index.md) records decisions, verification
  and work still under review.

## Build the manual locally

Run `make docs-doxygen` to refresh the [C++ API reference](docs/html/index.html).
Run `make docs-pdf` to refresh it and build the complete manual at
`outputs/izzi-manual.pdf`. See the [PDF setup and checks](docs/building.md#pdf-manual).

## Publish the manual

The [public manual](https://bdekoz.github.io/izzi.public/) is a curated
snapshot of committed `HEAD`. It includes documentation, examples, schemas,
publication configuration and root documentation. The source headers and
local production files stay in the source checkout. The publisher maps
header links to available API pages and leaves the names of excluded local
artifacts as plain text. Missing public targets fail the link audit.

Review a local snapshot first. After checking it, use the second command to
publish the committed edition.

```sh
scripts/publish-public-mirror.sh --dry-run
scripts/publish-public-mirror.sh --push
```

Add `--regen-doxygen` to regenerate and commit the API reference before
publication. Doxygen runs once with `SOURCE_BROWSER = NO`. The snapshot also carries
the three workflow diagrams and their hardware inventory from
`resources.static/workflows/` into `docs/workflow-diagrams/`, and the
finished HTML, PDF and SVG in `outputs/polyhedral-atlas/`.
