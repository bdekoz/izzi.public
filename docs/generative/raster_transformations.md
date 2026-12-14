# Raster transformations

[Manual](../../index.md)

An SVG can display a photograph by reference or redraw its tones as dots
and strokes. Use an image reference to keep the original pixels. Choose
engraving when you need control over the physical size and spacing of marks.

## Choose a route

| Task | How to start | Example or reference |
| --- | --- | --- |
| Place an image | Give `izzi::image_element` a source, position, width and height. Keep a relative image file with its SVG. | [Placement example](../../examples/image-1.cc) · [SVG elements](../html/izzi-svg-elements_8h.html) |
| Try engraving without a photograph | Use five bands of luminance and a mask covering the whole image. | [Draw five tones](#draw-five-tones) |
| Engrave a photograph | Supply decoded luminance, a subject mask and a crop. Choose a recipe and a print width. | [Portrait engraving](#portrait-engraving) · [Renderer revisions](#renderer-revisions) · [C++ example](#example-call) |
| Adjust the marks | Set the mix of dots, lines and crosshatching. Compare the effects of width, contour emphasis and flow. | [Tapered cut controls](#tapered-cut-controls) · [Parameter proofs](#exploration-design) |
| Combine a portrait with type and ornament | Use `render_fragment` and match the page's drawing units per millimeter. | [Anniversary 24](../composition/index.md#anniversary-24) · [Portrait and print workflow](../workflow/visual/tool_portrait_print.md) |
| Draw ornamental cuts without a photograph | Construct an engraving path, a routed braid or a variable-width burin cut. | [Engraving namespace](../html/namespaceizzi_1_1engraving.html) · [C++ example](patterns/guilloche-expanded-field.md#standalone-engraving-paths) |

[Portrait C++ API](#portrait-engraving-c-api) · [Build and check](#build-and-check) · [Core declarations](#core-declarations) · [SVG and paint declarations](#svg-and-paint-declarations)

## Draw five tones

This example supplies a small raster in memory. The source has five
bands of linear luminance. A mask filled with ones includes the entire
rectangle. A photograph would need a decoder to supply the same two
planes. Save the program as `raster_transformations.cc`.

![Five bands progress from sparse marks at left to close crosshatching at right](../image/raster_transformations.png)

```cpp
#include <izzi-svg-portrait.h>
#include <iostream>
#include <vector>

int main()
{
  namespace p = izzi::portrait;
  p::plane tone{100, 60, std::vector<float>(6000)};
  p::plane mask{100, 60, std::vector<float>(6000, 1)};
  const float levels[] = {0.9f, 0.55f, 0.28f, 0.10f, 0.02f};
  for (int y = 0; y < 60; ++y)
    for (int x = 0; x < 100; ++x)
      tone.samples[100*y + x] = levels[x/20];

  p::source_view input{"five-tones", tone.view(), mask.view()};
  p::prepare_spec prep;
  prep.algorithm = "tensor-flow/1";
  prep.crop = {0, 0, 100, 60};
  prep.analysis_long_edge = 100;
  const auto fields = p::prepare(input, prep);
  auto recipe = p::engraving_stipple_hatch_v3();
  recipe.width_mm = 25;
  recipe.seed = 24;
  const auto drawing = p::resolve(fields, recipe);
  if (drawing.statistics.marks == 0) return 1;
  std::cout << p::render_svg(drawing, {});
}
```

Run from the root of the source checkout.

```sh
c++ -std=c++20 -Isrc raster_transformations.cc -o raster_transformations
./raster_transformations > raster_transformations.svg
```

Inspect the change in the marks from light to dark. Save the first SVG,
change `recipe.width_mm = 25` to `recipe.width_mm = 12.5` and rebuild.
Compare both drawings at the same physical scale. At half the width,
the renderer fits fewer marks to preserve the specified print widths and
gaps. Shrinking the original SVG would halve the diameter of every dot.
For an ink change, keep the marks and [change the paint](#boundaries).

## Portrait engraving

The C++20 `izzi::portrait` renderer turns a selected part of a photograph
into physical vector marks. The same recipe can engrave a face, a group
or the full frame.

<a id="boundaries"></a>

### Preparation, resolution and paint

1. **Prepare.** An adapter orients the photograph, converts its color profile
   and supplies linear luminance, a crop and a subject mask. Set the mask
   to one everywhere for a whole photograph. `prepare` computes tone,
   support and direction fields.
2. **Resolve.** Call `resolve` with the prepared fields, a recipe, the final
   width in millimeters, a seed and a resource budget. It returns the
   marks and coverage diagnostics. A different width requires new geometry.
3. **Paint.** Use `render_svg` for a standalone document or `render_fragment`
   for a group. Reuse the marks to change ink or placement. The page
   adapter adds fades, guilloche, lettering and layout.

```mermaid
flowchart LR
  A[Oriented photograph and recorded support mask] --> B[prepare: tone-flow or tensor-flow]
  B --> C[Owned tone and direction fields]
  C --> D[resolve at final size in mm]
  D --> E[Dots, filled lines, crosshatching and optional contours]
  E --> F[SVG with izzi colors]
  E --> G[Geometry inspection and coverage checks]
```

### Renderer revisions

| Recipe ID | Preparation used by the proof driver | Marks | Earlier recipe ID |
| --- | --- | --- | --- |
| `engraving-stipple-hatch/1` | `tone-flow/1` | Stipples and short hatch passes | `stipple-hatch/1` |
| `engraving-stipple-hatch/2` | `tone-flow/2` | Contour-following dot rows and curved shadow dashes | `hedcut/2` |
| `engraving-stipple-hatch/3` | `tensor-flow/1` | Tapered cuts, dot rows and shadow crosshatching | `banknote/1` |

In the **native driver**, `engraving-stipple-hatch` selects `/3` and the
resolved recipe records its full version. **Default-constructed C++ settings**
select `/1`. Use `stipple_dominant_v1()` for the dot-led `/1` preset.

The original recipe IDs and C++ factories still replay saved work with the same
recipe and geometry hashes. To reproduce an archived SVG or JSON receipt byte
for byte in the pinned environment, pass its original driver mode. New `/2`
output calls the shadow layer `shadow-dashes`. New receipts use `contour_rows`
and `tapered_cuts` for the revision-specific settings.

## Portrait engraving C++ API

<a id="fit-with-izzi"></a>

Include `<izzi-svg-portrait.h>` for the examples below. As in the
[surface-tension API](../html/izzi-svg-surface-tension_8h.html), geometry
and paint are separate. The core takes decoded planes and performs no file I/O.

| Installed header | Responsibility | Reference |
| --- | --- | --- |
| [izzi-portrait.h](../html/izzi-portrait_8h.html) | Borrowed image views, owned preparation, specifications, validation and resolution | [Core API](../html/izzi-portrait_8h.html) |
| [izzi-svg-portrait.h](../html/izzi-svg-portrait_8h.html) | SVG documents and fragments with `izzi::color_qi` paint | [SVG adapter](../html/izzi-svg-portrait_8h.html) |

The Python adapters read recipes and write JSON receipts. A C++
`izzi-portrait-json.h` adapter and solid shadow masses remain proposals.
See the [November 30 review](../development/sessions/20261130.documentation_review_2.md)
for the original scope.

### Example call

The function below uses revision `/1`. For `/2` see
[contour-following rows](#contour-following-stipple-rows). For `/3` see
[the tapered cut contract](#tapered-cut-contract). Keep the decoded image
and mask alive through `prepare`. A plane exposes a view only from an
lvalue. Both the prepared fields and the resolved geometry own their data.

<!-- docs-example: fragment -->
```cpp
namespace p = izzi::portrait;

std::string make_portrait(p::source_view source, p::pixel_rect crop)
{
  p::prepare_spec prep;
  prep.crop = crop;
  prep.tone.brightness = 0.03;
  prep.tone.contrast = 1.15;
  const auto prepared = p::prepare(source, prep);

  auto spec = p::engraving_stipple_hatch_v1();
  spec.width_mm = 38;
  spec.seed = 2026111324;
  const auto geometry = p::resolve(prepared, spec);

  p::paint_spec paint;
  paint.ink = izzi::color::rurikon;
  p::svg_options output;
  output.id_prefix = "v01-front-face-a";
  output.title = "De Kosnik anniversary portrait";
  return p::render_svg(geometry, paint, output);
}
```

For the anniversary's 1000-unit-wide trim, set `units_per_mm` to
`1000 / 155.956` and translate the fragment into place. This converts
millimeters to the host's drawing units. Give every instance a distinct
`id_prefix`, including for accessible titles and descriptions. For palette
trials, choose inks from `izzi::spectrum<izzi::palette_kind::izzi_hue>()`,
excluding the `none` sentinel.

The first anniversary adapter
used elliptical emphasis, faded edges, drypoint strokes or bowed gravure
carriers and brown ink. The second adapter
uses Pillow for EXIF orientation and ICC conversion, saves polygon masks
and sends little-endian float planes to the
[native driver](../../examples/portrait-engraving-plates.cc).
An optional detector can suggest a selection. The stored crop and mask
determine which features survive, including glasses and face coverings.

<a id="contracts-that-make-the-api-durable"></a>

## Rendering contracts

### Inputs, coordinates and ownership

| Input | Contract |
| --- | --- |
| Planes and crop | All planes share the oriented source dimensions. Crops are half-open pixel-edge rectangles with pixel centers at `(x + 0.5, y + 0.5)`. Measure `row_stride` in float samples. Check the last addressed sample against the span with checked arithmetic. |
| Luminance | Supply finite linear-light Y in `[0,1]`. Unpremultiply color when necessary, decode the sRGB transfer function or explicitly convert the input profile, then compute luminance. Multiply authored coverage by source alpha. |
| Membership | Threshold `subject_mask` at `subject_threshold` in `(0,1]`. Preserve holes and disconnected components. A missing mask or a crop with no selected pixels is an error. An all-white selected area produces a valid empty, transparent engraving. |
| Feature protection | A field in `[0,1]` redirects selected hatch passes toward stippling around features such as eyes or glasses. Missing protection is zero. |
| Direction | Supply `(cos(2 theta), sin(2 theta))` and confidence. Opposite vectors give the same hatch orientation. Normalize positive-confidence directions. Zero confidence selects the versioned image field or fallback. |

Trace the selected region at source resolution before reducing the analysis
grid. `support` stores boundary rings in normalized crop coordinates using
the revision's contour and saddle rules. Include their vertices in the
budget. Exclude background pixels before every smoothing or flow operation
so a dark wall cannot bleed into a face. Fading inward from the boundary
reduces mark density.

Preserve the crop aspect ratio and account for the sampling step on each
axis in derivative and flow calculations. The analysis long edge is capped
at source resolution. If the image lacks detail for the physical mark size,
the renderer reports a diagnostic.

A single mask can select two faces. To give each person a different seed
or tone setting, make separate selections over the same source buffer.

### Tone and mark synthesis

The `tone-flow/1` contract first maps linear Y to the sRGB grayscale transfer
curve `g`. It then applies the following normalized operations in order:

```text
u = clamp((g - black_point) / (white_point - black_point), 0, 1)
v = clamp(contrast * (u - 0.5) + 0.5 + brightness, 0, 1)
darkness = pow(1 - v, gamma)
```

Require `0 <= black_point < white_point <= 1`, finite brightness in `[-1,1]`,
nonnegative contrast and positive gamma. Neutral settings preserve the input
grayscale response. Automatic percentile levels may be an adapter convenience,
but it must store the resolved black/white points. Replaying a recipe never
re-estimates them from a different crop or background.

The `engraving-stipple-hatch/1` engine uses a seeded jitter lattice for density-controlled
stippling, streamlines following a
smoothed orientation field, and optional source-edge contours. Weighted Voronoi
stippling is a useful algorithm reference for distributing dots by image tone
([Secord, 2002](https://www.cs.ucdavis.edu/~ma/SIGGRAPH02/course23/notes/papers/Secord.pdf)).
Orientation-guided hatching has a useful precedent in
[Hertzmann and Zorin, 2000](https://mrl.cs.nyu.edu/publications/illustrating-smooth/),
which operates on 3D surfaces. For this 2D API, image-derived directions are a
heuristic that supplied guidance can correct; they do not recover facial 3D
shape. The engine revision pins the actual sampling and integration algorithms.

Stippling and hatching share one target coverage field. Target coverage is
`darkness * maximum_local_coverage * inward_edge_fade`. A hatch's eligibility
ramps smoothly between `darkness_begin` and `darkness_full`; its `share` is
further multiplied by `(1 - feature_suppression * feature_protection)`. Eligible
nonnegative shares are normalized at each sample. Sparse contours consume
coverage first; the remaining budget is distributed across eligible passes.
Hatch IDs are unique and cannot use the reserved `stipples` or `contours` IDs.
Overlapping painted areas are counted as a union. Adding a shadow pass must not
apply the full darkness again. Unrepresentable tone produces a diagnostic.

`engraving_stipple_hatch_v1()` emphasizes flowing primary hatches, stippled transitions
and a restrained second direction in shadows. `stipple_dominant_v1()` favors stippling and
shorter hatches. These are frozen recipes of the same primitives. Neither name
promises that an arbitrary photograph automatically meets a likeness target.

Admit only marks whose full extent fits the original mask. Revision `/1`
rejects even a dot or rounded hatch whose bounding rectangle touches an
excluded pixel. This can lighten concave edges. A conservatively dilated
grid enforces gaps within each pass. Different passes can cross.

The reported area, peak coverage and tone error estimate the union of
footprints at `coverage_sample_mm` and `coverage_window_mm`. A physical
proof shows which dots, gaps and facial details survive printing.

<a id="contour-aligned-hedcut-revision"></a>

### Contour-following stipple rows

`tone-flow/2` uses the same explicit tone transform, then mixes 70% original
darkness with 30% mask-normalized neighborhood darkness. A separably smoothed
structure tensor provides the tangent direction. The neighborhood radius is
12 analysis pixels, with Gaussian sigma 5. Supplied direction guidance still
overrides the inferred direction according to its confidence. The fallback
angle is used only where no tensor direction exists; it is not blended across
the whole photograph as it was in `/1`.

`engraving-stipple-hatch/2` requires this preparation revision. It traces separated integral
curves and places variable dots along their arc lengths. Darker marks become
short, round-ended curved dashes; bounded residual stippling fills spaces in
deep shadows. High-contrast portions of the 0.5 darkness contour are traced
first to retain frames, lips and other source features. This is image analysis,
not an anatomical reconstruction. The existing feature-protection plane is
retained in preparation and provenance but does not suppress `/2` marks;
there is no crossing hatch pass to suppress.

The dot rows and connected shadows draw on the newspaper portraits in
[Kevin Sprouls's portfolio](https://www.sprouls.com/): aligned dots, connected
feature contours, open highlights and denser directional shadows. The
[isophote-based research by Kim et al.](https://asu.elsevierpure.com/en/publications/automated-hedcut-illustration-using-isophotes/)
supports using both image edges and shading directions. This implementation
is an independent deterministic C++ method; it does not implement their full
algorithm or use a style-transfer model.

For the [stage 2 anniversary portraits](../development/sessions/20261113.guilloche_anniversary_24_stage_2.md),
pass the decoded `source`, its dimensions and a `resource_budget` named
`budget`. The before/after review
compares all sixteen selections at the same physical width.

<!-- docs-example: fragment -->
```cpp
izzi::portrait::prepare_spec preparation;
preparation.algorithm = "tone-flow/2";
preparation.crop = {0, 0, image_width, image_height};
auto fields = izzi::portrait::prepare(source, preparation, budget);
auto recipe = izzi::portrait::engraving_stipple_hatch_v2();
recipe.width_mm = 32;
recipe.seed = 20261113;
auto marks = izzi::portrait::resolve(fields, recipe, budget);
auto svg = izzi::portrait::render_svg(marks, {});
```

The frozen `engraving_stipple_hatch_v2()` defaults are 0.28 mm row spacing, 0.10–0.23 mm
dots, up to 0.85 mm shadow dashes, and 0.10 mm feature contours with minimum
contrast 0.20. The minimum clear gap is 0.04 mm; the sampled local coverage
ceiling is 0.82. These are proof settings, not measured printer capabilities.
`stipple.diameter_mm` is the minimum dot diameter in `/2`. Stippling must be
enabled with share 1 and the hatch-pass list must be empty. Contour settings
remain configurable. The `contour_rows()` settings are hashed only for `/2`.

The `contours`, `shadow-dashes` and `stipples` layers share exact capsule
clearance and a sampled union-coverage ceiling. The largest dot plus the
print gap must fit the row spacing. Spacing and support can leave dark
areas too light, recorded as `TONE_UNDERRUN`. Compare the result at print
size because revisions `/1` and `/2` use different coverage ceilings.

### Validation, bounded work and replay

`validate` returns diagnostics for specific fields. Invalid input to
`prepare` or `resolve` throws `std::invalid_argument`. Budget exhaustion
throws `resource_error` without returning partial artwork. An allocation
failure raises `std::bad_alloc`. SVG emission validates edited shapes, IDs
and paint, including duplicate overrides and overrides for missing layers.

Budgets cover input addressing, owned fields, coverage grids, candidate
generation, integration, marks, vertices, temporary geometry and SVG bytes.
Storage estimates include container capacity and scratch space. Caller
buffers, allocator bookkeeping and other process memory fall outside them.
Work counters charge field scans, neighborhood taps, candidate steps and
footprint operations. Use a separate preview recipe and receipt.

For replay, pin the numeric environment, traversal order, integer random
generator and algorithm revisions. Derive each layer's random stream from
the seed and stable layer ID. Reordering unrelated layers preserves their
streams. Adding a pass can still redistribute tone.

| Record | What to preserve |
| --- | --- |
| Source | File hashes, decoder and profile versions, active plane samples, dimensions, mask and guidance. Exclude padding, normalize signed zero, and reject NaNs and infinities. |
| Preparation | Source identity, settings, sampling and algorithm revision. Changing a prepared field invalidates the hash and requires another `prepare` call. |
| Recipe | Preparation hash, engraving settings, seed and physical width. Write binary64 numbers at round-trip precision. Use the exact width in cache keys even when two labels round to the same decimal. |
| Geometry | Ordered layers and final coordinates. Cache paint and placement separately. Save the resolved geometry for exact future reproduction. |

The driver replay test covers widths that share a displayed label.
Within a pinned build, replay is byte-repeatable. Across compilers and
architectures, compare geometry and rendered output with tolerances.
Review contrast after recoloring.

Named `/1` algorithms and `_v1` presets keep their behavior. New behavior
uses a new revision. Unknown revisions are rejected. Adapter JSON records
defaults, stable names and external file hashes. The header-only API
provides source and schema migration guidance without promising binary
ABI stability. Prefer named assignments when settings may gain new fields.

<a id="expanded-reference-banknote-model"></a>

## Tapered cuts and crosshatching

The stage 3 tapered cuts draw on the eleven banknote photographs in
`resources.rizal/transnational-portraiture-engraving`, including their broken
facial rows, long hair cuts, crossing meshes and selective feature outlines.
The anniversary photographs supply the likeness. The banknotes guide the marks
and composition. The reference atlas
records orientations, source hashes and observations.

The atlas and [parameter proofs](#exploration-design) come from the generated
stage 3 delivery. For the checked-in recipes and review records, see the
stage 3 study.
For the full edition workflow, see the
[portrait/print edition map](../workflow/visual/tool_portrait_print.md).

<a id="banknote-contract"></a>

### Tapered cut contract

With revision `/3`, pass the decoded `source` and its pixel dimensions
to the following code inside a function. The stage 3 adapter reuses
the photograph crops and masks, records the 1.5th and 98.5th percentile
grayscale levels inside the mask and applies the chosen contrast and gamma.

<!-- docs-example: fragment -->
```cpp
namespace p = izzi::portrait;
p::prepare_spec prep;
prep.algorithm = "tensor-flow/1";
prep.crop = {0, 0, image_width, image_height};
prep.analysis_long_edge = 600;
prep.tone.contrast = 1.65;
prep.tensor.radius = 18;
prep.tensor.sigma = 7;

auto recipe = p::engraving_stipple_hatch_v3();
recipe.width_mm = 32;
recipe.seed = 2026111424;
recipe.tapered_cuts().dot_percentage = 33;
recipe.tapered_cuts().line_percentage = 33;
recipe.tapered_cuts().crosshatch_percentage = 33;
recipe.tapered_cuts().maximum_width_mm = 0.14;
recipe.tapered_cuts().contour_emphasis = 0.5;
recipe.tapered_cuts().flow_follow = 0;
recipe.tapered_cuts().maximum_turn_rad = 0;

p::resource_budget budget;
budget.maximum_work_units = 2'000'000'000;
budget.maximum_working_pixels = 8'000'000;
auto fields = p::prepare(source, prep, budget);
auto marks = p::resolve(fields, recipe, budget);
auto svg = p::render_svg(marks, {}, {}, budget);
```

Cuts use filled paths with rounded ends. Exact capsule envelopes enforce
clearance within each pass. Long rejected cuts undergo bounded bisection
to retain admissible portions. Different passes may cross within the
shared coverage ceiling.

<a id="banknote-controls"></a>

### Tapered cut controls

**DLH** stands for dot, line and hash (crosshatch). These three numbers
allocate tone. The engine divides each weight by their positive sum,
so 33/33/33 gives equal thirds. The settings 100/0/0, 0/100/0 and 0/0/100
select pure modes. All-zero and nonfinite mixtures are invalid. Mark counts
and measured ink areas can differ from those weights.

| Public field | Meaning and constraints |
| --- | --- |
| `tapered_cuts().dot_percentage` | Relative tone weight for coherent dot rows; finite 0-100 |
| `tapered_cuts().line_percentage` | Relative tone weight for tapered primary cuts; finite 0-100 |
| `tapered_cuts().crosshatch_percentage` | Relative tone weight for two crossing shadow directions; finite 0-100 |
| `tapered_cuts().maximum_width_mm` | Maximum **line** width, including contour and hatch cuts; independent of dot diameter |
| `tapered_cuts().minimum_width_mm` | Narrowest cut and rounded end; must meet the print minimum |
| `tapered_cuts().maximum_dot_diameter_mm` | Independent maximum dot size; at least the stipple minimum |
| `tapered_cuts().row_spacing_mm` | Physical separation of rows; must accommodate maximum cut/dot size plus gap |
| `tapered_cuts().maximum_length_mm` | Maximum cut centerline length; rounded caps extend by the end radius |
| `tapered_cuts().taper_fraction` | Fraction of each cut used for each end taper, in (0, 0.5] |
| `tapered_cuts().highlight_darkness` | Transition from short light-area cuts to longer dark-area cuts |
| `tapered_cuts().shadow_darkness` | Onset of cross-hatching; in (highlight threshold, 1) |
| `tapered_cuts().crossing_angle_rad` | Included angle between the two hatch orientations, centered on primary flow |
| `tapered_cuts().feature_suppression` | Suppression of hatching by the authored feature-protection plane, 0-1 |
| `tapered_cuts().contour_emphasis` | Strength of source feature contours, 0-1; zero disables the layer |
| `tapered_cuts().flow_follow` | Blend of source-derived orientation and the preparation fallback direction, 0-1 |
| `tapered_cuts().maximum_turn_rad` | Maximum change in direction per integration step, 0-pi/2 |
| `prepare.fallback_angle_rad` | Direction of straight flow when `flow_follow=0` |
| `prepare.tensor.radius`, `.sigma` | Mask-normalized tensor smoothing, in analysis pixels |
| `prepare.tensor.tone_smoothing` | Blend of raw and smoothed darkness, 0-1 |
| `prepare.tone.contrast`, `.gamma`, `.brightness` | Explicit source tone controls, independent of mark mix |

Hatching is eligible only in shadows. Its two directions each receive half
the eligible allocation. Ineligible or feature-protected hatch tone remains
open paper. A pure hatch portrait consequently leaves highlights largely
blank. Minimum widths, support, spacing, crossings and coverage constraints
can prevent realization of the requested tone; receipts retain `TONE_UNDERRUN`.
Deep shadows can saturate rather than following a perfectly linear tone ramp.

Contour emphasis is separate from DLH. It traces high-contrast portions of
the 0.5 darkness isocontour, reducing the admitted contrast threshold from
0.24 toward 0.08 as emphasis increases. Cut width grows from the minimum to
65% of the available width range. These contours consume shared coverage
first; DLH operates on the remaining local tone. The pure-mode labels describe
DLH, so a pure-dot case with nonzero contour emphasis also contains the clearly
identified `feature-contours` layer.

Flow blends unoriented double-angle vectors. With follow=0 and turn=0,
primary cuts are straight and parallel to the fallback direction. With
follow=1, they follow the tensor field, subject to the turn limit. Integration
steps are half a row pitch. Source feature contours preserve source curves
even when the surrounding mark flow is straight.

### Exploration design

The main source is P12-2 at 32 mm wide. Eight transfer checks use the glasses
portrait P08-1 and the photographed covering P18-2 at their recorded physical
widths. All sources, tone levels, seeds and resolved controls are in
parameter-space.json.

Start with the high-contrast, low-curve proof
or interactive comparison.
The full explorer PDF
includes all 124 cases, independent of active web filters, with section
bookmarks and a complete numeric case index across 23 pages.
The complete flow/contour proof
and width sweep
use actual-size vectors. Enlarged source and result PNGs, recipes, measurements
and geometry hashes accompany each case.

- **44 width cases:** eleven DLH mixtures, including equal thirds and the
  three pure modes, at 0.065, 0.100, 0.140 and 0.180 mm maximum line width.
- **8 transfer cases:** three pure modes and 20/55/25 on each additional source.
- **72 expanded cases:** equal thirds and the three pure modes, crossed with
  contour emphasis 0/0.5/1, straight/restrained/full flow, and contrast 1.04/1.65.
- **24 highlighted cases:** the high-contrast subset with straight or restrained
  flow, collected in a dedicated two-page proof.

The expanded grid fixes the maximum line width at 0.140 mm. Straight flow uses
follow=0 and turn=0; restrained uses follow=0.25 and turn=0.045 radians; full
uses follow=1 and turn=0.22. Contour, flow and contrast are varied independently.
Width comparisons retain fixed dot size, flow, tone and physical size.

Measured layer fractions normalize the independently rasterized area of each
layer at 600 dpi. The full artwork is rasterized separately for union area,
so overlapping layers are not double-counted in total coverage. Layer fractions
and DLH weights answer different questions and are labeled separately.

### Implementation and reproduction

The public structures and validation are in [izzi-portrait.h](../html/izzi-portrait_8h.html).
The independent synthesis is in izzi-portrait-engraving-stipple-hatch.inc,
registered in the installation manifest. The native adapter accepts `engraving-stipple-hatch/3`
`KEY=VALUE` overrides and writes round-trip precision receipts. Tone overrides
are `tone_contrast`, `tone_gamma`, and `tone_brightness`; the flow direction
override is `flow_angle_rad`. Other keys match the `tapered_cuts()` field names.

The whole-photograph holiday adapter also uses `analysis_long_edge` (an integer
from 16 through 4096) and `coverage_sample_mm` to fit larger physical plates
within the existing resource budget. These driver overrides map directly to
preparation and print settings; the default values remain 600 pixels and
0.025 mm. The holiday study
uses 800 pixels and 0.05 mm, all-one rectangular support, and no face crop.
Its native vector geometry is generated at the final placed size.

```sh
python3 scripts/explore-anniversary-portrait.py
python3 scripts/render-guilloche-anniversary-24-stage3.py --deliver
python3 scripts/check-guilloche-anniversary-24-stage3.py --replay
```

### Review findings

The 124 cases produced 103 distinct geometry hashes. Pure dots stayed
identical across all four line-width caps. Pure lines responded to tighter
caps. A cap wider than the requested cuts leaves them unchanged. The
straight and restrained settings produced a different rhythm from full
tensor flow while preserving independent control of the contours.

In the high-contrast, equal-DLH comparison with restrained flow, contour
emphasis clarified glasses and mouth boundaries. These measurements apply
to P12-2 at 32 mm.

| Contour emphasis | Contour marks | Rasterized union area |
| ---: | ---: | ---: |
| 0 | 0 | 139.70 mm² |
| 0.5 | 254 | 147.43 mm² |
| 1 | 304 | 153.98 mm² |

Pure hatching left highlights sparse, especially on the transfer portrait
with a bright covering. The twenty-pair study includes five compositions
with equal DLH, contrast 1.65, contour 0.5, follow 0.25, turn 0.045 and
a 0.140 mm line cap. Use the controlled proofs to isolate a single setting.
The [session record](../development/sessions/20261114.guilloche_anniversary_24_stage_3.md)
and artifact validation
document the comparisons.

Whole-sheet tension, moiré phase, negative space and palette roles belong
to the composition. Test the 0.055 mm cuts, 0.03 mm gaps, neon colors and
duplex alignment on the intended paper.

## Build and check

Run the portrait and engraving checks from the source root.

```sh
make configure
cmake --build build/cmake --target izzi_portrait izzi_portrait_engraving_stipple_hatch izzi_portrait_plates izzi_engraving_patterns
ctest --test-dir build/cmake --output-on-failure -R '^(portrait\.|engraving\.)'
```

The optional `engraving.lettering` check is registered when fontTools, Shapely
and HarfBuzz are available. Full gallery exports additionally need the adapter
dependencies listed in [Dependencies](../dependencies.md#portrait-and-print-adapters-november-2026).
The generic form/composition books and these photograph-based editions have
separate reproduction commands and coverage records.

### Implementation and acceptance

The November 13–14, 2026 reviews covered the core API and
[tapered cuts](#tapered-cuts-and-crosshatching). The core tests
exercise input validation, row padding, canonical hashes, mask holes,
background isolation, mark containment, white input, edited fields, replay,
recoloring, size changes, resource limits and SVG escaping. Both GCC and
Clang passed the C++20 warning checks, standalone headers, linkage across
two translation units, the installed consumer and ASan/UBSan. The ptrace
wrapper prevented LeakSanitizer from running.

The stage 2 gallery
includes twenty compositions and actual-size portrait, pattern, centering
and palette PDFs. Compare stipple-only, hatch-only, hatch-led and stipple-led
recipes on a clear face, a pair and a covered face. Source and mask
comparisons, prepared fields and receipts accompany the SVGs. Check likeness
and print quality separately, especially where the receipt reports
`TONE_UNDERRUN`.

## Core declarations

Use the installed headers in a program. These excerpts show the current
interface. The headers also retain earlier factory and field names for
source compatibility. The default settings are starting points for proofs.

<!-- docs-example: fragment -->
```cpp
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace izzi::portrait {

inline constexpr std::string_view api_version = "izzi-portrait-1";

struct plane_view {
  std::span<const float> samples;
  std::size_t width = 0, height = 0, row_stride = 0; // Stride in samples.
};

struct plane {
  std::size_t width = 0, height = 0;
  std::vector<float> samples; // Packed rows, owned storage.
  plane_view view() const &;
  plane_view view() const && = delete;
};

struct pixel_rect {
  std::size_t x = 0, y = 0, width = 0, height = 0;
};

struct point_uv { double x = 0, y = 0; }; // Normalized crop coordinates.

struct line_field_view {
  plane_view cos_2theta, sin_2theta, confidence;
};

struct source_view {
  std::string id;
  plane_view linear_luminance; // Linear-light Y, finite, [0,1].
  plane_view subject_mask;     // Required membership coverage, [0,1].
  std::optional<plane_view> feature_protection;
  std::optional<line_field_view> direction_guidance;
};

struct tone_spec {
  double black_point = 0, white_point = 1;
  double brightness = 0, contrast = 1, gamma = 1;
};

struct tensor_flow_spec {
  std::size_t radius = 16;
  double sigma = 6;
  double tone_smoothing = 0.22;
};

struct prepare_spec {
  std::string algorithm = "tone-flow/1";
  pixel_rect crop;
  std::size_t analysis_long_edge = 1600;
  double subject_threshold = 0.5;
  double fallback_angle_rad = 0.6;
  tone_spec tone;
  tensor_flow_spec tensor;
};

enum class severity { information, warning, error };
struct diagnostic {
  severity level;
  std::string code, field, message;
};

struct resource_budget {
  std::size_t maximum_input_pixels = 64'000'000;
  std::size_t maximum_working_pixels = 4'000'000;
  std::size_t maximum_marks = 300'000;
  std::size_t maximum_vertices = 3'000'000;
  std::size_t maximum_work_units = 100'000'000;
  std::size_t maximum_owned_bytes = 512 * 1024 * 1024;
  std::size_t maximum_svg_bytes = 64 * 1024 * 1024;
};

class resource_error : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

struct prepared_portrait {
  std::string source_id, input_sha256, preparation_sha256;
  prepare_spec specification;
  std::vector<std::vector<point_uv>> support; // Source-derived even-odd rings.
  plane darkness, subject_mask, feature_protection;
  plane cos_2theta, sin_2theta, flow_confidence;
  std::vector<diagnostic> diagnostics;
};

struct stipple_spec {
  bool enabled = true;
  double share = 0.35;
  double diameter_mm = 0.12;
};

struct hatch_spec {
  std::string id = "hatch-primary";
  double share = 0.65;
  double darkness_begin = 0.15, darkness_full = 0.45;
  double angle_offset_rad = 0;
  double pitch_mm = 0.35, width_mm = 0.10, maximum_length_mm = 2;
  double feature_suppression = 0;
};

struct contour_spec {
  bool enabled = false;
  double width_mm = 0.10;
  double minimum_contrast = 0.12;
};

struct print_spec {
  double minimum_line_width_mm = 0.08;
  double minimum_dot_diameter_mm = 0.10;
  double minimum_gap_mm = 0.06;
  double maximum_local_coverage = 0.55;
  double coverage_window_mm = 1;
  double coverage_sample_mm = 0.025;
};

struct contour_rows_spec {
  double row_spacing_mm = 0.28;
  double maximum_dot_diameter_mm = 0.23;
  double shadow_darkness = 0.52;
  double maximum_dash_length_mm = 0.85;
};

struct tapered_cuts_spec {
  double dot_percentage = 20, line_percentage = 55, crosshatch_percentage = 25;
  double contour_emphasis = 0;
  double flow_follow = 1;
  double maximum_turn_rad = 0.22;
  double row_spacing_mm = 0.22;
  double maximum_dot_diameter_mm = 0.18;
  double minimum_width_mm = 0.055, maximum_width_mm = 0.17;
  double maximum_length_mm = 4.5;
  double taper_fraction = 0.22;
  double highlight_darkness = 0.18;
  double shadow_darkness = 0.62;
  double crossing_angle_rad = 1.12;
  double feature_suppression = 0.85;
};

struct engraving_spec {
  std::string algorithm = "engraving-stipple-hatch/1";
  double width_mm = 35; // Height follows the crop's aspect ratio.
  std::uint64_t seed = 0;
  double edge_fade_mm = 0.3;
  double geometry_tolerance_mm = 0.005;
  stipple_spec stipple;
  std::vector<hatch_spec> hatches {hatch_spec{}};
  contour_spec contours;
  print_spec print;
  contour_rows_spec& contour_rows();
  const contour_rows_spec& contour_rows() const;
  tapered_cuts_spec& tapered_cuts();
  const tapered_cuts_spec& tapered_cuts() const;
};

struct point_mm { double x = 0, y = 0; };
struct dot_mark { point_mm center; double radius_mm = 0; };
struct filled_path {
  std::vector<std::vector<point_mm>> rings; // Implicitly closed, even-odd fill.
};
struct mark {
  std::uint64_t id = 0;
  std::variant<dot_mark, filled_path> geometry;
};
struct mark_layer {
  std::string id;
  std::vector<mark> marks;
};

struct portrait_statistics {
  std::size_t marks = 0, vertices = 0;
  double estimated_painted_area_mm2 = 0;
  double estimated_peak_local_coverage = 0;
  double estimated_tone_rmse = 0;
};

struct resolved_portrait {
  std::string source_id, preparation_sha256, recipe_sha256, geometry_sha256;
  engraving_spec specification;
  double width_mm = 0, height_mm = 0;
  std::vector<mark_layer> layers;
  portrait_statistics statistics;
  std::vector<diagnostic> diagnostics;
};

[[nodiscard]] std::vector<diagnostic>
validate(const source_view&, const prepare_spec&, const resource_budget& = {});

[[nodiscard]] std::vector<diagnostic>
validate(const prepared_portrait&, const engraving_spec&,
         const resource_budget& = {});

[[nodiscard]] prepared_portrait
prepare(const source_view&, const prepare_spec&, const resource_budget& = {});

[[nodiscard]] resolved_portrait
resolve(const prepared_portrait&, const engraving_spec&,
        const resource_budget& = {});

[[nodiscard]] engraving_spec engraving_stipple_hatch_v1();
[[nodiscard]] engraving_spec stipple_dominant_v1();
[[nodiscard]] engraving_spec engraving_stipple_hatch_v2();
[[nodiscard]] engraving_spec engraving_stipple_hatch_v3();

} // namespace izzi::portrait
```

## SVG and paint declarations

`render_svg` writes physical width and height in millimeters.
`render_fragment` emits a self-contained group. Dots become circles, and
hatches and contours become filled outlines. `filled_path` uses the even-odd
rule for holes. `geometry_tolerance_mm` controls cap subdivision and
streamline step size, with a minimum of 1e-6 mm and a bounded subdivision
count.

<!-- docs-example: fragment -->
```cpp
#include "izzi-svg-color.h"

namespace izzi::portrait {

struct layer_ink {
  std::string layer_id;
  izzi::color_qi color {izzi::color::black};
};

struct paint_spec {
  izzi::color_qi ink {izzi::color::black};
  std::vector<layer_ink> overrides;
  std::optional<izzi::color_qi> paper; // Absent means transparent background.
};

struct svg_options {
  std::string id_prefix = "portrait";
  std::string title, description;
  double units_per_mm = 1;
};

[[nodiscard]] std::string
render_svg(const resolved_portrait&, const paint_spec&,
           const svg_options& = {}, const resource_budget& = {});

[[nodiscard]] std::string
render_fragment(const resolved_portrait&, const paint_spec&,
                const svg_options& = {}, const resource_budget& = {});

} // namespace izzi::portrait
```
