# Rendering a visualization document

[Manual](../../../index.md) › [Visualization](index.md)

Use `izzi.visualization/1` when a chart must travel as JSON from a data producer to the native CLI or browser renderer. The wider inventory covers typed C++ graphs, linked maps, matrices and study figures with their own data inputs. [Choose a visualization](index.md) · [Inventory of existing forms](assessment_plan.md)

## Match the measure to a renderer

| JSON kind | Fields and output |
| --- | --- |
| `line-graph` | `points` contains ordered x/y observations. `points_secondary` adds a second series. Marker and weekend-band options control how the time series reads. [Weekly line example](../../../examples/visualization-alpha60-includes.cc) |
| `bar-graph` | `bars` contains ordered label/value pairs. Their values determine the lengths of horizontal bars. [Vendor ranking](../../../examples/visualization-bar-graph-horizontal.cc) |
| `bar-histogram` | `bins` contains lower bound, upper bound and count for each interval. The bounds determine width and the count sets height. [Media-size distribution](../../../examples/visualization-bar-graph-vertical.cc) |
| `grid` | Each point contributes one rectangle. Both readers accept an optional `columns` value. Omission or zero selects automatic sizing. [Grid renderer](../../html/izzi-svg-visualization_8h.html) |
| `table` | `headers` and `rows` produce HTML with a screen-reader caption, column headers and a table body. [Render CLI](../../../examples/visualization-render.cc) |
| `chord-graph` | Each row identifies a source, target and optional weight. The SVG arranges endpoints around a circle. [Chord layout](../../html/izzi-svg-visualization_8h.html) |
| `kusama-graph` | Headers supply category IDs, with generated IDs as the fallback. Their ordinal positions form a low orbit. [Orbit encodings](kusama-and-chord.md) |

Set `title`, `description` and `source` to identify the subject and provenance. The CLI reads `stem` for the output filename, and the chart's `viewport` supplies its dimensions. The HTML table uses its title as the caption. [Document and emitters](../../html/izzi-svg-visualization_8h.html)

## Choose the right data source

The Alpha60 builder reads media-object and cumulative records, weekly observations and GeoJSON. Its metadata input defaults to the v2 work records under `alpha60-swarm-metadata/metadata`. The include generator records document and source hashes. Document builder · Include generator

Several charts require a typed adapter. A cast-age orbit weights its categories by frequency. A flattened age chord pairs actor and playing ages for one work or an aggregate. The country examples prefer the Round 3 report and count a distinct country association once per cast entry per sampled work. The principal-cast ethnicity example keeps missing confirmed assertions visible. [Age orbit](../../../examples/visualization-radial-kusama-swarm-age.cc) · [Age chord](../../../examples/visualization-chord-swarm-aggregate.cc) · [Country associations and interpretation](kusama-and-chord.md#round-3-country-associations--2026-09-23) · [Principal-cast comparison](../../../examples/visualization-radial-kusama-swarm-ethnicities.cc)

## Examples and checks

Run `make visualization-check` with Node.js on the path. It builds the native CLI and runs each fixture through the CLI, the shipped WebAssembly module and the C++ JSON writer. The eight-column grid must remain one row, the two line series must retain their marks, and the HTML table must retain its header and cell order. Chart fixtures · Parity test

In C++, pass a parsed JSON object to `izzi::visualization_from_json` and write the resulting document with `izzi::emit_visualization_json`. The CLI exposes the same round trip with `--emit-json`. It preserves the second series, table cells, grid columns, axis and marker settings, weekend spans and provenance. Omitted fields acquire the document defaults. [Reader and writer](../../html/izzi-svg-visualization_8h.html)

```sh
build/cmake/tests/izzi_visualization_render --emit-json tests/data/visualization/two-series.json
```
