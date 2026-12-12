# Generative visualization families

Use `izzi.visualization/1` for a chart that the native CLI or WebAssembly renderer can read from JSON. The C++ library, browser viewers and study renderers also provide data forms with their own inputs. The inventory identifies each form's measure, visual encoding and working source. [Inventory of existing forms](generative_visualization/assessment_plan.md) · [Visualization document API](html/izzi-svg-visualization_8h.html)

## Choose a chart

| Reading task | JSON kind | Input and example |
| --- | --- | --- |
| Follow change across observations | `line-graph` | Ordered x/y points, with an optional second series, point markers and weekend bands. [Weekly series](../examples/visualization-alpha60-includes.cc) |
| Compare named categories | `bar-graph` | Ordered label/value pairs become horizontal bars. [OTT vendor ranking](../examples/visualization-bar-graph-horizontal.cc) |
| Read a numeric distribution | `bar-histogram` | The lower and upper bounds of each bin set its width. The count sets its height. [20-bin media-size histogram](../examples/visualization-bar-graph-vertical.cc) |
| Count entries or look up exact values | `grid`, `table` | One rectangle per point, or an HTML table from column headers and rows. Alpha60 input adapter |
| Inspect relationships or enumerate categories | `chord-graph`, `kusama-graph` | Source/target rows with optional weights become circular chords. The document Kusama form places category IDs in ordinal order. [Chord and orbit guide](generative_visualization/kusama-and-chord.md) |

## Forms with other inputs

| Form | Where to start |
| --- | --- |
| Frequency-weighted Kusama orbits, flattened actor/playing-age chords and cohort comparisons | The metadata adapters read cast entries and country associations. The annual results charts use a separate endpoint picker for overlapping series. [Metadata encodings and examples](generative_visualization/kusama-and-chord.md) · [Interactive title picker](generative_visualization/kusama-and-chord.md#interactive-title-picker) |
| Typed radial and directed flow layouts | `izzi.graph/1` resolves radial-orbit and linear-chord scenes. Synchronized views can share node IDs and exact-value tables. [Typed graph guide](graph.md) · [Dual-view renderer](html/izzi-svg-graph-guilloche_8h.html) |
| Count/share matrices, gauges, bubble plots and share diagrams | The paired-triangle matrix uses color to show both a count and a share of its row total. The Olympics example includes its exact-value table. [Matrix guide and rendered example](development/sessions/20260915.count-share-matrix.md) · [Comparisons and distributions](generative_visualization/assessment_plan.md#comparisons-distributions-and-change) |
| Maps, linked views and study figures | Geographic viewers size circles or paired bars by role counts. The wider inventory includes parent–child lattices, contour plots, waveforms, spectrograms and calibration grids. [Maps and linked views](generative_visualization/assessment_plan.md#maps-and-linked-views) · [Study figures](generative_visualization/assessment_plan.md#figures-used-in-repository-studies) |

## Examples and checks

Run `make visualization-check` with Node.js to exercise the native examples and compare all seven JSON kinds with the shipped WebAssembly renderer. Both readers honor explicit grid columns. The fixtures also check that writing and reading a document preserves the rendered SVG or HTML. Weekly line example · [Chart fixtures and CLI](generative_visualization/visualization.md#examples-and-checks) · [Verification and source data](generative_visualization/assessment_plan.md#data-sources-and-verification)
