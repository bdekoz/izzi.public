# Indexed cuts, eccentric lace, braids, spatial ink and relief

[Manual](../../../index.md) › [Patterns](index.md)

Four native geometry builders and two plate paint operations reproduce distinctions that matter on paper. Turn the index between passes to change a dial's grain. Change a signed gear ratio to redraw a lace crossing. Move an ink transition without moving the lines it colours. The comparison sheet places these effects beside existing izzi controls at the same physical scale. The historical survey identifies the objects and workshop accounts behind each study. [Survey and implementation record](../../development/sessions/20261122.guilloche_expanded_field.md)

![Twelve guilloche studies arranged in four regional rows, each with a same-scale control](images/guilloche-expanded-field.png)

## Comparison sheet and print proof

In the checkout at `/home/bkoz/src/izzi`, the default build writes these two files.

| File | Full path |
|---|---|
| Editable 22 × 17 inch comparison sheet, with one SVG layer per cell in the 3-column, 4-row grid | `/home/bkoz/src/izzi/outputs/guilloche-expanded-field/guilloche-expanded-field-22x17.svg` |
| 600 dpi print proof, 13,200 × 10,200 pixels | `/home/bkoz/src/izzi/outputs/guilloche-expanded-field/guilloche-expanded-field-22x17-600dpi.png` |

Print at 100% on 22 × 17 inch stock. The footer has four line weights and a separate 0.25 pt clear-gap gauge. The SVG uses 1,584 × 1,224 drawing units, one per point. Crossings and tangent contacts in the artwork can close up by design.

## Render a sheet or a single example

From the repository root, run the following command to build the sample renderer and write the proof. The full sheet requires Python with lxml and fontTools and the Inkscape command-line exporter. The native executable can render individual JSON examples on its own.

```sh
make guilloche-expanded-field BUILD_DIR=build/expanded-field
```

The target writes the full-size files under `outputs/guilloche-expanded-field/`. To choose another directory, set `GUILLOCHE_EXPANDED_OUTPUT` on the same make command. The eight source scenes and the sheet preview are included in the checkout. [Editable JSON scenes](../../../examples/generative/guilloche-expanded-field) · [Sheet preview](images/guilloche-expanded-field.png)

In that directory, `gallery/` holds three standalone plates and `studies/` holds ten transparent companion studies. The derived JSON recipes, individual SVG swatches and resolved scene parameters are in `recipes/`, `swatches/` and `resolved/`, respectively.

To render just the three-cord frame and inspect its resolved parameters, use the native executable directly.

```sh
cmake -S . -B build/expanded-field
cmake --build build/expanded-field --target izzi_guilloche_expanded_field
build/expanded-field/izzi_guilloche_expanded_field \
  examples/generative/guilloche-expanded-field/treccia.json \
  /tmp/treccia.svg /tmp/treccia.resolved.json
```

The renderer writes geometry in the scene's drawing units. The imposition script places each native swatch in points. To generate the vectors alone, run the script with `--svg-only`. [Native example](../../../examples/guilloche-expanded-field.cc) · Sheet and gallery recipes

To reverse the over-under order, use `jq` to change `crossings` in a copy of the scene and render it alongside the original.

```sh
jq '.layout.geometries[0].crossings = [-1, 2]' \
  examples/generative/guilloche-expanded-field/treccia.json > /tmp/treccia-reversed.json
build/expanded-field/izzi_guilloche_expanded_field \
  /tmp/treccia-reversed.json /tmp/treccia-reversed.svg /tmp/treccia-reversed.resolved.json
```

Open `/tmp/treccia.svg` and `/tmp/treccia-reversed.svg` at the same zoom. Follow the teal cord to a crossing where it runs over another cord in the original. The gap in the teal cord at that same crossing in the second SVG shows where it now passes underneath.

## Saved authoring examples

All eight files are complete scenes. Their palette uses normal compositing and their canvas is transparent, so a reserve can reveal whatever lies beneath the SVG.

| Scene | Change to try | What to look for |
|---|---|---|
| [Indexed cam](../../../examples/generative/guilloche-expanded-field/indexed-cam.json) | Try `index_steps: [0]`, `[0.5]`, `[0.0625]` and the uneven signed schedule. | At radius 100, twelve inward passes follow the same 24 lobes. The lobes align, alternate, advance steadily or change direction. |
| [Rocking and pumping](../../../examples/generative/guilloche-expanded-field/pumping.json) | Switch the follower from `roller` to `point` on both fields. | One motion displaces the cut sideways. The other varies the width of a straight groove. |
| [Eccentric lace](../../../examples/generative/guilloche-expanded-field/eccentric-lace.json) | Change only the sign of the third numerator or set its radius to zero. | The small loops cross differently. With the third stage disabled, the two larger stages trace the roulette control. |
| [Three-cord frame](../../../examples/generative/guilloche-expanded-field/treccia.json) | Change `crossings` from `[1,-2]` to `[-1,2]`. | Follow the teal cord through the corners. Its identity persists while the overpasses reverse. |
| [Paper reserve](../../../examples/generative/guilloche-expanded-field/paper-reserve.json) | Remove the paint entry for plate 0 and leave the entry for plate 1. | The open circle reveals the lower ink. With both entries present, coloured stock shows through the whole opening. |
| [Divided ink](../../../examples/generative/guilloche-expanded-field/divided-field.json) | Move both middle stops together. | A sharp boundary moves across the diagonal strokes. |
| [Continuous ink](../../../examples/generative/guilloche-expanded-field/rainbow-field.json) | Move the endpoints or reorder the colours while keeping offsets ascending. | At the same sheet coordinate, strokes from two different groups receive the same ink. |
| [Relief ruling](../../../examples/generative/guilloche-expanded-field/relief-rulings.json) | Change `lateral_throw` or rotate all three ruling sets together. | The plane retains its pitch. Convex and concave surfaces deflect corresponding samples in opposite directions. |

## Native geometry

The C++ builders live in `izzi::guilloche`. Each takes an origin in drawing units and a spec. Add its result to `scene_spec::compositions` and select the ink with `plate_index`. The four JSON geometry names belong under `layout.geometries`. Geometry coordinates, feed, spacing and throw use drawing units. Angles and eccentric stage phases use radians. [C++ declarations and builders](../../html/izzi-svg-guilloche_8h.html) · [Scene schema](../../../schemas/izzi.guilloche-scene-1.schema.json)

### Indexed rose and straight-line cutting

`make_indexed_cut` accepts `indexed_cut_spec`. Choose a rotary or straight course, `smooth`, `rounded` or `asymmetric` cam, and a point or roller follower. Set `span` for a straight course and `radius` for a rotary course. Each pass advances by the signed `feed`. The cam completes `lobes` periods on each course.

Pass zero starts at index zero. After each pass, add the next entry in `index_steps`, cycling the array when necessary. One index unit is **one lobe period**. For absolute indices of 0, 0.20, 0.12 and 0.39 which return to zero on pass four, supply `[0.20, -0.08, 0.27, -0.39]`. Keep at least 16 sample intervals per lobe. Rotary paths repeat the first point at the seam.

The roller uses a weighted three-position average of the periodic cam. In rocking mode the resulting lift displaces the centerline. In pumping mode it controls a burin outline whose width ranges from the plate stroke width to that width plus `amplitude × depth_width`. This graphic model describes the visible groove on the page. Cut and ruling implementation · [Burin outline](../../html/izzi-burin_8h.html)

### Compound eccentric centerlines

`make_compound_eccentric` accepts `compound_eccentric_spec`. Each stage has a radius, signed integer numerator, positive denominator and initial phase. Speeds are absolute in the drawing frame. At input angle `t`, sum each rotating vector at angle `t × numerator / denominator + phase`, then invert the mathematical y component for SVG. Independent x and y scales describe an authored oval. Sheet placement preserves those proportions.

The sampler reduces the rational frequencies and finds their common period, including fractional turns. A zero-radius stage is disabled and a zero-speed stage supplies a fixed offset. At least one active stage must move. The limits are eight stages, 256 input turns and 65,536 intervals per centerline. `samples_per_turn` must also provide at least 16 intervals per revolution of the fastest active stage. A family of `strands` offsets the phases of stages after the first by `phase_step`, centered on the middle strand.

{% raw %}
```cpp
#include <izzi-svg-guilloche.h>

int main()
{
  namespace g = izzi::guilloche;
  g::compound_eccentric_spec train;
  train.stages = {{7, 1, 1, 0}, {2, -7, 4, 0}, {0.8, 5, 2, 0}};
  train.samples_per_turn = 1250;
  auto lace = g::make_compound_eccentric({120, 90}, train);
  lace.family.count = 9;
  lace.family.phase_step = 0.18;
  g::scene_spec sheet;
  sheet.id = "lace";
  sheet.title = "Compound eccentric lace";
  sheet.width = 240;
  sheet.height = 180;
  sheet.plates = {{"ink", "#213b4d", 0.65}};
  sheet.compositions = {lace};
  return g::resolve(sheet).paths.empty();
}
```
{% endraw %}

With the third radius set to zero, the native regression compares all 5,001 points with izzi's 11/4 hypotrochoid at tracing distance 2. The third stage at +5/2 or −5/2 changes the crossings while retaining four-turn closure. Regression

### Routed braid

`make_routed_braid` accepts `routed_braid_spec`. Choose `straight`, `circle` or `frame`. The frame follows a rounded rectangle with tangent quarter-circle corners. Each cord has a stable identity and one or more filaments. `lane_spacing` separates cord centerlines and `filament_spacing` sets the pitch inside each cord. Optional `cord_inks` assigns one diagnostic colour per identity.

Each signed entry in `crossings` swaps adjacent **lanes**. Positive 1 passes lane 1 over lane 2. Negative 2 passes lane 3 over lane 2. The signs determine which cord is interrupted. The gap calculation uses the local crossing angle, the full bundle width and `clearance`. The sampler measures `pitch` along the course per swap. For a closed course it fits whole copies of the crossing sequence until the cord permutation returns to identity. The effective pitch is the perimeter divided by that fitted event count.

For geometry without a scene, `izzi::engraving::routed_braid(spec, stroke_width)` returns visible runs with `cord`, `filament`, `closed` and sampled points. Both entry points use the same sampler and budgets. [Engraving API](../../html/izzi-engraving-braid_8h.html)

### Relief-driven ruling

`make_relief_ruling` accepts `relief_ruling_spec`. Set the aperture to `ellipse` or `rectangle`, select `angle` and `pitch`, and use `interval` for distance between samples along a pass. At each sample the algorithm evaluates the height and displaces the point along the ruling's normal by `lateral_throw × (height + height_offset)`. An optional `stroke_width` overrides the plate width.

The built-in surfaces are `plane`, `dome`, `hollow` and `step`. The dome uses `max(0, 1 − r²)²` in normalized elliptical coordinates. The hollow reverses its sign. The stepped surface has a flat plateau and a cubic shoulder. A derivative bound rejects a throw large enough to reverse adjacent passes before allocating paths. The proof's portrait control lights the same dome and sends its luminance and aperture through the existing tonal portrait engine. The two methods respond to different inputs. [Native examples and dome illumination](../../../examples/guilloche-expanded-field.cc)

## Standalone engraving paths

Include `izzi-engraving-patterns.h` to generate one of nineteen ornamental
constructions without assembling a scene. Width, height and pitch share the
caller’s drawing units. Each returned path carries points and flags for
closure and fill. The caller chooses the aperture and paint.
[Engraving reference](../../html/namespaceizzi_1_1engraving.html)

```cpp
#include <izzi-engraving-patterns.h>

int main()
{
  izzi::engraving::pattern_spec spec;
  spec.kind = izzi::engraving::construction::diamond_repeat;
  spec.width = 120;
  spec.height = 80;
  spec.pitch = 10;
  const auto paths = izzi::engraving::resolve(spec);
  return paths.empty();
}
```

For stable cord identities and underpass gaps, call `izzi::engraving::routed_braid`
with a crossing sequence and stroke width. For a variable-width cut, supply
`burin_outline` with a sampled centerline, one width per point, and a cap
tolerance in the same units. A closed centerline repeats its first sample.
[Routed braid](../../html/izzi-engraving-braid_8h.html) · [Burin outlines](../../html/izzi-burin_8h.html) · [Guilloche scene API](../../html/namespaceizzi_1_1guilloche.html)

Both C++ listings are standalone consumers of the installed package. Each
returns success when its construction produces paths. [Run the documentation release check](../../building.md#documentation-checks-and-api-generation)

## Spatial ink and paper

A palette paint entry names a zero-based `plate_index`. A `spatial_ink` has two distinct endpoints and two to sixteen ordered colour stops. Equal offsets create an abrupt boundary. A range of offsets produces continuous colour within a single curve. The renderer emits user-space linear gradients. A sheet-space field stays anchored when a plate is registered or rotated. A plate-space field follows that plate, including frame registration. Its resolved metadata records the final sheet coordinates.

`reserve_from` identifies a plate carrying stencil geometry. Its strokes and filled shapes remove ink from every plate that names it. The source stencil is hidden from the printed artwork. Counters and unmarked areas admit the underlying ink or stock. Reference a single stencil from both inks to cut through both. Whole-scene colour ramps by line index remain available through `multicolor_line`. [Native plate renderer](../../html/izzi-svg-guilloche_8h.html) · [Complete two-ink reserve](../../../examples/generative/guilloche-expanded-field/paper-reserve.json)

## Read the sheet and companion studies

| Row | Left | Center | Right |
|---|---|---|---|
| France | Three concentric grains and labelled grain samples | Four index schedules on one cam | Barleycorn under a translucent green tint with an open oval |
| Netherlands | Off-center circle reserved in two inks | Identical meshes in divided and continuous inks | Twenty-five modules of fine weave clipped to visible parent bands |
| Italy | Three-cord frame and two-cord circular course | Two reserved rosettes joined by an outlined-letter cartouche | A half-pitch phase change within the circular region of a two-screen field |
| United States | Two impressions of one surround, three “De Kosnik” word bands and a “24” reserve | An eighth-sector, an eight-part die and a joined strip | Plane, convex and concave at identical pitch with the tonal control |

For a single composition, open `gallery/zoned-dial.svg`, `gallery/open-aperture.svg` or `gallery/stock-counter.svg` inside the output directory. Each standalone SVG contains its own editable vectors and only the stock required for that composition.

The generator writes ten transparent companion SVGs under `outputs/guilloche-expanded-field/studies/`. Open `reserve-polarity.svg` on coloured stock to compare positive linework, a single-ink knockout and a two-ink knockout. In `shared-ink-boundary.svg`, the upper mesh is divided between two independently rendered groups. The lower mesh is a single impression. In `stepped-rulings.svg`, the same plateau receives zero, positive and negative throw.

For placement studies, compare `oval-and-strip.svg`, `knot-quadrant.svg`, `braid-pavement.svg` and `zoned-medallion.svg`. The last joins interrupted outer rulings and closed oval beads to a woven annulus and a lanceolate center with radial rays. All three zones share one bottom crop. `register-front.svg` and `register-back.svg` use the same registration crosses. Reflect the back horizontally for viewing through the front. `register-overlay.svg` shows the assembled die.

The six native review entries are `guilloche-indexed-cut`, `guilloche-compound-eccentric`, `guilloche-routed-braid`, `guilloche-relief-ruling`, `guilloche-spatial-ink` and `guilloche-paper-reserve`. The four geometry families also have explicit graph composite dispatch. [Review catalogue](../../html/izzi-review-catalog_8h.html) · [Graph integration](../../html/izzi-svg-graph-guilloche_8h.html)

## Verification

After generating the sheet, run these commands to check the geometry, authoring examples and full-size proof. The example check uses Python's `jsonschema` package. The full proof check also uses Pillow and Inkscape. It reads the PNG density, checks layer count and swatch references, samples the paper reserve and colour field, and measures the clear space between the two footer rulings. It also renders the transparent companion studies to compare knockout coverage, continuity across the ink-field boundary and the assembled front/back registration.

```sh
cmake --build build/expanded-field --target izzi_guilloche_expanded_contract
ctest --test-dir build/expanded-field -R '^guilloche\.expanded-field' --output-on-failure
python3 tests/guilloche-expanded-proof.py \
  --native build/expanded-field/izzi_guilloche_expanded_field \
  --proof outputs/guilloche-expanded-field
```
