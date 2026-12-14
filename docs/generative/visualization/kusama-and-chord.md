# Kusama and chord graphs

[Manual](../../../index.md) › [Visualization](index.md)

Izzi provides two interfaces for static Kusama and chord graphs.

- The generic `visualization_document` facade in `izzi-svg-visualization.h`.
- Typed alpha60-swarm-metadata adapters in `izzi-swarm-metadata.h`,
  `izzi-svg-radial-swarm-metadata.h`, and `izzi-svg-graphs-chord.h`.

The metadata adapters read JSON files directly. They do not depend on the
Alpha60 C++ runtime.

## Choosing a graph

| Question | Graph | Encoding |
| --- | --- | --- |
| How frequent is each category? | radial Kusama | angle and satellite size represent the count; equal counts share an orbit cluster |
| Which actor-age bucket is related to which playing-age bucket? | flattened age chord | the connector joins the two age positions; color identifies the playing-age bucket |
| Which arbitrary entities are connected? | generic circular chord | each row is a source, target, and optional weight |
| Which nearby line endpoint do I want to inspect? | [interactive title picker](#interactive-title-picker) | each dot and its title select one chart series |

The metadata Kusama graph shows marginal frequencies. Each connector in a
chord graph represents a recorded source/target pair.

## Radial Kusama

Include `izzi-svg-radial-swarm-metadata.h` for the metadata adapter.

```cpp
#include "izzi-svg-radial-swarm-metadata.h"

const auto data = izzi::load_swarm_metadata_visualization_data(
  metadata_directory, { "succession-301" });
izzi::radial_kusama_swarm_metadata(
  data, "radial-kusama-swarm-age", izzi::k::v4k_h,
  240, 32, false);
```

`swarm_metadata_kusama_values(counts)` converts a metadata count map to the
`id_value_umap` accepted by the radial renderer. Compound age labels use
`actor age -> playing age` in the SVG. Use
`draw_swarm_metadata_kusama(...)` to place an orbit in an existing document,
which is useful for multi-panel comparisons. Its
`grouping_centerlines` option draws one white centerline from the origin to
each unique grouping's numeric marker, including groupings moved into a high
orbit by collision avoidance. `center_orbit` can hide the center circle and
direction arrow for a ray-only layout. `sort_strings_by_size` selects
length-based or alphabetical ordering inside an equal-value grouping, and
`grouping_centerline_width` scales the rays for larger viewports.

The renderer requires at least one positive value. With weighted glyphs,
angle and satellite radius both follow the value. Collision avoidance can
move adjacent values into a high orbit; allow roughly five base radii of
clearance when it is enabled. Reduce the radius or disable collision avoidance
when a small multiple supplies enough separation on its own.

The metadata examples draw the following measures on 3840-pixel-wide viewports.

- `visualization-radial-kusama-swarm-age` counts normalized
  `identity.cast_leads[].ages` values for one record;
- The eight country examples read the selected slice's counts and country set
  from the report. Round 3 counts a country association once per actor cast
  entry in a sampled work. The White and Mixed views split observations
  into 1–5, 6–20 and 21+ occurrence panels. [Country associations](#round-3-country-associations--2026-09-23)
- `visualization-radial-kusama-swarm-ethnicities` joins complete principal
  credits to confirmed person-review ethnicity tags for `ironheart-01` and
  `altered-carbon-02`.

The boundary-country examples use a one-unit marker only when a country has zero
observations, so the country remains visible while every positive value retains
its exact radius. A sphere label contains only `Country (code)`; the grouping
number supplies the count once, and equal-value country labels are alphabetized.
Nationality metadata is descriptive and is not evidence that a work qualifies
for the slice.

The country examples prefer `reports/candidates/h15-v3.generated.json`
and fall back to the Round 2 report when available. The five original
programs also support the older v7.4 method and candidate-ID registry.
Passing the method file as their second argument selects that legacy path.
[Country example entry point](../../../examples/visualization-radial-kusama-swarm-countries.h) · [Round 2 and 3 report reader](../../../examples/visualization-radial-kusama-swarm-round2.h)

The ethnicity example counts confirmed review tags, not inferred identities.
One principal lead can contribute more than one tag. A lead without a
confirmed ethnicity assertion contributes to the explicit
`no confirmed ethnicity` bucket.

The generic `emit_kusama_graph(document, output)` facade is intentionally
simpler. It places `document.headers`—or generated point IDs—on a low orbit.
Use the typed adapter when the value, clustering, and collision behavior must
come from metadata counts.

## Interactive title picker

All ten Alpha60 annual results graphs for 2017–2026 use **Kusama v2**.
The picker lets you choose among lines that end close together.
[Live graphs and release checks](../../development/sessions/20261211.line_graph_hover_ux_kusama_v2.md#stage-2-rollout-20172026)

Hover over or tap a final dot or its title. If another series ends within
**10 CSS pixels** of that dot, a transparent orbit opens at the pointer
or touch location. With the keyboard, focus a series and press Enter to
center the orbit on its final dot.

The picker measures each endpoint directly from the active endpoint,
center to center. A dot exactly 10 pixels away qualifies. Resizing the
chart can change which endpoints fall within that radius. The set stays
fixed while you move to a leaf. [2025 graph](https://alpha60-devops.github.io/alpha60-results-2025/#2025-results) · [2026 graph](https://alpha60-devops.github.io/alpha60-results-2026/#2026-results)

Each title starts **5 CSS pixels** beyond the painted edge of its dot,
measured along the spoke. The leaves can extend across the plot frame
and turn into view at a browser edge. Move directly from the hub to a
leaf, or tap a leaf after opening the orbit. The active line stays
highlighted while you choose. Click or tap the dot or title to pin that
series at its own endpoint week.

Use Tab or Shift+Tab to move between leaves. The focused leaf has an
underlined title and a hollow dot. The focus ring fits inside the dot’s
original edge, preserving the gap. Press Enter or Space to pin the series.
The arrow keys then step through its observations. Escape clears the selection.

In v2 the weekly tooltip shows the active series name and its chart label
disappears until the series loses activation. The orbit hides the weekly
tooltip while its leaves are visible. Choosing a leaf shows the chosen
series’ weekly count again. The tooltip text is 1.25 times
the v1 size. Once a mouse activates a series, it can move twice as far from
its line or weekly dots while continuing to inspect it.

The picker script sends an ordered list of collection keys and display
labels to the WebAssembly renderer when it first needs an orbit. The
renderer accepts at least two members and emits one focusable SVG button
per pair. Picker script · WebAssembly renderer · [Radial glyph helper](../../html/izzi-svg-radial-kusama_8h.html)

```json
{"kind":"kusama-picker","members":[["release-a","First release"],["release-b","Second release"]]}
```

With Emscripten activated and the RapidJSON headers installed, run this
from the Izzi repository root to rebuild the browser runtime.

```sh
EMCC=em++ bash scripts/build-visualization-wasm.sh resources.static/wasm
```

Serve the generated `izzi-visualization.js` and `izzi-visualization.wasm`
beside `izzi-graph-hover-txt-polyline-red-kusama.js`. Load the picker script
before the weekly hover controller. Ordinary point inspection remains
available if the renderer fails to load. Build script · [Annual graph browser checks](https://github.com/bdekoz/alpha60/blob/3b1d370793577bc285888562359842c37667f4cf/scripts/check-annual-kusama-browser.mjs)

Set `data-kusama-picker="v2"` on the figure for the centered orbit.
A bare `data-kusama-picker` or `data-kusama-picker="v1"` selects the
scrollable picker beside the title. The annual generator records the
selected version in the graph receipt and reuses it on refresh. Use
`--picker-version v1` or `--picker-version v2` to switch a year explicitly.
[Annual generator](https://github.com/bdekoz/alpha60/blob/194329110a3bbdfa7132bff6f775b9aec314f65c/scripts/annual_results_graph.py)

## Flattened age chord

Include `izzi-svg-graphs-chord.h` for the swarm-metadata age chord.

```cpp
#include "izzi-svg-graphs-chord.h"

const auto data = izzi::load_swarm_metadata_chord_data(
  metadata_directory, { "game-of-thrones-610" });
izzi::h_chord_graph(data, "game-of-thrones-610");
```

The horizontal axis is the normalized age domain. Plain actor-age counts rise
above it. A compound value such as `60-69 playing 30-39` produces a connector
from the actor-age position to the playing-age position below the axis.
Connector color identifies the playing-age bucket. An unknown or ambiguous
playing-age endpoint uses a dashed connector. When actor and playing ages
occupy the same bucket, the occurrence is folded into the marginal count
instead of drawing a zero-length connector.

Partial numeric ranges such as `40-45` and `40-47` normalize to `40-49`.
Counts are metadata occurrences, not distinct people or canonical works, so a
record containing multiple values can contribute to multiple buckets.

`h_chord_graph` accepts two layout controls after the viewport:

- `y_scale`, in `(0, 1]`, controls the available vertical graph extent; and
- `bar_width`, greater than zero, controls the marginal and playing bars.

`render_swarm_metadata_chord(...)` is the convenience entry point that loads
selected collection keys and renders in one call. Passing an empty key list to
the loader aggregates every JSON record in the metadata directory.

The generic `emit_chord_graph(document, output)` API is a separate circular
layout. It reads each `document.rows` entry as `source`, `target`, and optional
numeric `weight`; `document.headers` can add isolated or explicitly ordered
node labels. It does not apply age normalization or swarm-metadata semantics.

## Building and running the examples

Build the visualization targets and focused tests with:

```sh
make visualization-check
```

The example programs are emitted under `build/cmake/tests/`. They write SVGs
to the current directory.

```sh
build/cmake/tests/izzi_visualization_chord-swarm-record \
  /path/to/alpha60-swarm-metadata/metadata game-of-thrones-610

build/cmake/tests/izzi_visualization_chord-swarm-aggregate \
  /path/to/alpha60-swarm-metadata/metadata

build/cmake/tests/izzi_visualization_radial-kusama-swarm-age \
  /path/to/alpha60-swarm-metadata/metadata succession-301

build/cmake/tests/izzi_visualization_radial-kusama-swarm-asian-countries \
  /path/to/alpha60-swarm-metadata

build/cmake/tests/izzi_visualization_radial-kusama-swarm-black-countries \
  /path/to/alpha60-swarm-metadata

build/cmake/tests/izzi_visualization_radial-kusama-swarm-latinx-countries \
  /path/to/alpha60-swarm-metadata

build/cmake/tests/izzi_visualization_radial-kusama-swarm-multi-countries \
  /path/to/alpha60-swarm-metadata

build/cmake/tests/izzi_visualization_radial-kusama-swarm-white-countries \
  /path/to/alpha60-swarm-metadata

build/cmake/tests/izzi_visualization_radial-kusama-swarm-ethnicities \
  /path/to/alpha60-swarm-metadata
```

The focused CTests are
`visualization.swarm-metadata-chord` and
`visualization.swarm-metadata-radial-kusama`.

## Interpretation and accessibility

- In the metadata Kusama graph, orbit angle and glyph size encode frequency.
- Read a chord connector as a recorded relation, not as causation.
- Preserve explicit unknown, ambiguous, zero, and missing-review states.
- Put the data source, unit of count, and any display-only baseline in the SVG
  description or subtitle.
- Do not rely on connector color alone; labels and line styles carry the
  bucket and uncertainty semantics.

Both metadata renderers add an SVG description and use Atkinson Hyperlegible
text. Callers composing a larger document remain responsible for a meaningful
document title, description, source note, and sufficient viewport clearance.

## Round 3 country associations — 2026-09-23

The eight swarm country examples prefer the canonical
`reports/candidates/h15-v3.generated.json` when present, then fall back to the
Round 2 artifact. The optional explicit legacy method argument still selects
the historical path. The reader accepts schema versions 2 and 3, uses the
Round 3 country catalogue, and renders the measure-specific explanation.

Round 3 counts one distinct country association per actor cast entry per sampled
work, combining citizenship, nationality, descent, category counting context,
and preserved legacy annotations. Repeated sources for the same entry/country
count once; repeated appearances across works count again. Country associations
do not assign identity or equal unique citizens. White and Mixed retain three
separate occurrence-band pages. Stable plate filenames and IDs are preserved.

Canonical metadata supplies all counts and the artifact digest. Its
`scripts/build-h15-round3-plates.py` builds these eight programs, verifies two
byte-identical SVG runs, and exports the twelve-page review. This bounded build
and the ten complete-example invocation tests pass; it does not claim a new
full-suite run of unrelated Izzi examples.
