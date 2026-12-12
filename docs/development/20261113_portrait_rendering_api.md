# Portrait engraving C++ API

The `engraving-stipple-hatch` renderer converts photographs into engraved
portraits. The core API (2026-11-13) and the [tapered-cut extension](#tapered-cuts-and-crosshatching)
(2026-11-14) are **implemented and digitally validated**. For an overview,
see [Portrait engraving](../portrait.md).
This API supports the [anniversary stage 2 work](sessions/20261113.guilloche_anniversary_24_stage_2.md)
and other photograph-to-vector portrait work. The standard-only
[core](../html/izzi-portrait_8h.html) and [SVG adapter](../html/izzi-svg-portrait_8h.html)
are installed public C++20 headers.

Use `izzi::portrait` with three primary operations: `prepare`, `resolve`, and
`render_svg`. Preparation owns normalized image fields; resolution produces
physical vector marks; SVG rendering applies color and serialization. A
support mask is an explicit input, including all-one support for whole photos.
Recoloring or moving an engraving reuses its geometry;
changing its physical size regenerates marks at the intended print dimensions.

For the stage-2 anniversary portraits, use `tone-flow/2` with `engraving_stipple_hatch_v2()`.
The `/1` preparation, recipes and geometry hashes remain compatible. The
before/after review
compares all sixteen source selections at the same physical width.

```mermaid
flowchart LR
  A[Oriented photograph and recorded support mask] --> B[prepare: tone-flow or tensor-flow]
  B --> C[Owned tone and direction fields]
  C --> D[resolve at final size in mm]
  D --> E[Dots, filled lines, crosshatching and optional contours]
  E --> F[SVG with izzi colors]
  E --> G[Geometry inspection and coverage checks]
```

## Renderer revisions

| Recipe ID | Preparation used by the proof driver | Marks | Earlier recipe ID |
| --- | --- | --- | --- |
| `engraving-stipple-hatch/1` | `tone-flow/1` | Stipples and short hatch passes | `stipple-hatch/1` |
| `engraving-stipple-hatch/2` | `tone-flow/2` | Contour-following dot rows and curved shadow dashes | `hedcut/2` |
| `engraving-stipple-hatch/3` | `tensor-flow/1` | Tapered cuts, dot rows and shadow crosshatching | `banknote/1` |

The unversioned name `engraving-stipple-hatch` selects `/3`. The native driver
and resolved recipe record its full version. Default-constructed C++ engraving
settings still select `/1`. Use `stipple_dominant_v1()` for the dot-led `/1`
preset.

The original recipe IDs and C++ factories still replay saved work with the same
recipe and geometry hashes. To reproduce an archived SVG or JSON receipt byte
for byte in the pinned environment, pass its original driver mode. New `/2`
output calls the shadow layer `shadow-dashes`. New receipts use `contour_rows`
and `tapered_cuts` for the revision-specific settings.

## Fit with izzi

Izzi is C++20 and header-only. Its [surface-tension API](../html/izzi-svg-surface-tension_8h.html)
already separates specifications, `resolve`, resolved geometry, resource
budgets, diagnostics and `render_svg`. The portrait API follows that pattern.

The stage 1 Python adapter
uses elliptical subject emphasis, a faded crop boundary, short drypoint strokes
or bowed gravure carriers. It retains background tone and hard-codes brown
paint while generating SVG. Stage 2 needs explicit face isolation, coordinated
stippling and hatching, stronger control of facial detail, and separate paint.

Installed headers and the deferred serialization extension:

| Header | Responsibility |
| --- | --- |
| `izzi-portrait.h` | Borrowed image views, owned preparation, specifications, validation and vector resolution; standard library only |
| `izzi-svg-portrait.h` | SVG document/fragment emission and existing `svg::color_qi` paint types |
| `izzi-portrait-json.h` | Later strict recipe/receipt serialization using izzi's existing JSON conventions |

Image codecs, EXIF orientation, ICC conversion and optional face detection live
in adapters. The core consumes decoded luminance and masks and performs no file
I/O. The stage 2 adapter uses Pillow for
EXIF/ICC decoding and explicit polygon masks, and writes little-endian float
planes to the [native review driver](../../examples/portrait-engraving-plates.cc).
All portrait mark generation runs in C++. A detector may suggest a selection,
but the persisted mask and crop determine the result. This also supports
sunglasses, face coverings and the supplied rabbit-mask portraits.

## Core declarations

These declarations show the current API. The installed header also retains
the earlier factory and field names for source compatibility. Defaults are starting proof settings, not claims about
printer capability. Include the installed header instead of copying declarations.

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

```cpp
#include "izzi-svg-color.h"

namespace izzi::portrait {

struct layer_ink {
  std::string layer_id;
  svg::color_qi color {svg::color::black};
};

struct paint_spec {
  svg::color_qi ink {svg::color::black};
  std::vector<layer_ink> overrides;
  std::optional<svg::color_qi> paper; // Absent means transparent background.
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

`render_svg` creates a standalone document with physical `width`/`height` in
millimeters. `render_fragment` creates one self-contained group for composition
into an existing SVG. `units_per_mm` converts local millimeters into the host's
user units; it does not resize the physical engraving. All IDs, including
accessible title/description references, receive the supplied prefix. Duplicate
paint overrides and overrides for missing layer IDs are errors. The caller
supplies a distinct prefix for each fragment instance in a composed document.

Dots become circles, and hatches/contours become filled vector outlines.
The first renderer emits constant-width, rounded hatch outlines and complete
dots. It conservatively rejects any mark whose full bounding rectangle touches
excluded source-mask pixels; it does not emit clipped partial dots. This keeps
all emitted geometry inside support without a hidden raster mask. The public
`filled_path` representation supports holes with the even-odd fill rule and
allows future clipped or variable-width algorithms without changing exporters.
`geometry_tolerance_mm` controls cap subdivision and streamline step size; the
minimum accepted tolerance is 1e-6 mm, with a bounded cap subdivision count.

## Example call

The caller keeps decoded image/mask storage alive for `prepare`. Everything
returned from `prepare` and `resolve` owns its data. An owning plane only exposes
a view from an lvalue, preventing accidental views into temporary storage.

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
  paint.ink = svg::color::rurikon;
  p::svg_options output;
  output.id_prefix = "v01-front-face-a";
  output.title = "De Kosnik anniversary portrait";
  return p::render_svg(geometry, paint, output);
}
```

For the anniversary's 1000-unit-wide trim, set `units_per_mm` to
`1000 / 155.956` and translate the returned fragment into the layout. Generate
each face at its final physical width. Color experiments use the same
`resolved_portrait`, with explicitly selected entries from
`svg::spectrum<svg::palette_kind::izzi_hue>()`; exclude its `none` sentinel.

## Contracts that make the API durable

### Inputs, coordinates and ownership

- All input planes share the full, already-oriented source dimensions. Crops
  are half-open pixel-edge rectangles; pixel centers are `(x + 0.5, y + 0.5)`.
  `row_stride` is measured in float samples. Validate the last addressed sample
  against the span using checked arithmetic before reading any pixels.
- Luminance is finite linear-light Y in `[0,1]`. An sRGB adapter decodes the
  sRGB transfer function before computing luminance; it converts other input
  profiles explicitly. Source alpha multiplies the authored subject coverage.
  Unpremultiply decoded color where necessary before luminance conversion.
- `subject_mask` is required membership, not detection confidence. Thresholding
  it at `subject_threshold` establishes the permitted support, including holes
  and disconnected components. The threshold must be in `(0,1]`. Missing masks
  and crops with no selected support are errors; an all-white selected face is
  valid and produces an empty, transparent engraving.
- Trace and retain the canonical support from the selected mask at source
  resolution before reducing the analysis grid. `support` stores the resulting
  rings in normalized crop coordinates, using a versioned contour/saddle rule
  and excluding the exterior. Tone-grid resampling cannot fill a mask hole or
  move the authoritative silhouette. Budget these boundary vertices too.
- Isolation precedes smoothing and tone/flow analysis: excluded background
  samples have zero weight in every neighborhood operation. Filtering cannot
  bleed a dark wall into the face. Edge fading is measured inward from the
  support boundary and changes mark density, not raster opacity.
- Preparation preserves crop aspect ratio. Sampling steps on each axis follow
  from the crop and recorded field dimensions; derivative/flow calculations
  account for those steps. The target long edge is capped at source resolution.
  Insufficient sampling for a chosen physical
  mark size produces a diagnostic. No silent upsampling creates facial detail.
- Feature protection is a separate `[0,1]` field. It suppresses specified hatch
  passes and redirects their tone allocation toward stippling; it does not
  erase eyes, glasses or mouths. Missing protection is zero. Supplied direction
  guidance uses `(cos(2 theta), sin(2 theta))` and confidence, so opposing vectors
  describe the same hatch orientation. Positive-confidence directions must be
  normalized; zero confidence uses the versioned image-derived field/fallback.
- One source selection may contain a pair of faces. Separate selections allow
  independent tone settings and seeds while borrowing the same source buffer.
  Masks preserve visible hair, glasses, facial coverings and expressions.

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

Every emitted footprint stays within the selected source-pixel support.
Admission checks include complete mark extents, including dot radii and hatch
width. Conservative rejection near concave boundaries can reduce edge density;
the result reports residual tone error. Within-pass gap exclusion uses a
sampled grid with a conservative dilation. Crossings between different hatch
passes are allowed and contribute their union to coverage. The first renderer
uses constant line widths and rounded caps. Highlights are unpainted openings.

Coverage measurements use the recorded `coverage_sample_mm` and
`coverage_window_mm` over unioned footprints. The reported area, peak coverage
and tone error are estimates at that sampling resolution. They are neither
exact geometric bounds nor printer ink-channel estimates. A print proof remains
the test of surviving dots, gaps and facial detail.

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

All three layers (`contours`, `shadow-dashes`, `stipples`) share exact
Euclidean capsule clearance and the sampled union-coverage ceiling. The
complete mark bounds must remain inside the original source mask. The maximum
dot diameter plus print gap must fit the row spacing. Work, spatial indices,
traced geometry and temporary allocations remain subject to the caller's
resource budget. The same CPU/compiler, inputs, seed and recipe reproduce the
same geometry; recoloring still leaves it untouched.

Dark regions can remain lighter than the requested tone under spacing and
support constraints. `TONE_UNDERRUN` reports that limitation. Compare appearance
at actual print size: the target coverage ceiling differs from `/1`, so the
two revisions' tone-error numbers are not a like-for-like quality score.

### Validation, bounded work and replay

`validate` returns structured field-addressed diagnostics. `prepare` and
`resolve` validate inputs and reject errors with `std::invalid_argument`;
resource admission or work exhaustion throws `resource_error`. SVG rendering
also validates caller-edited geometry and paint. Ordinary allocation failure
remains `std::bad_alloc`. No function returns partially successful artwork after
exhausting a limit.

Budgets admit input addressing, owned image/flow/coverage storage, candidate
generation, integration work, mark/vertex counts, temporary geometry and actual
SVG bytes. Storage admission uses conservative estimates for container capacity
and scratch; it is not an operating-system RSS cap. Caller-owned source buffers
and allocator bookkeeping are outside that estimate. Work counters charge
field scans, neighborhood taps, candidate steps and footprint/grid operations;
there is no unbounded retry or convergence loop.
Preview uses a separate explicit recipe and receives a separate receipt.
Prepared fields are inspectable values but must be retained together: changing
a field invalidates their preparation hash and requires another `prepare` call.
This avoids stale support/tone/flow combinations. Resolved geometry can be
inspected and edited; SVG output validates its shapes, IDs and paint again.

Reproducibility requires more than a seed. Pin the preprocessing and engraving
algorithm IDs, resolved numeric settings, field sampling, mask/guidance bytes,
physical width and seed. Use a specified integer PRNG, fixed traversal and
stable ordering; avoid implementation-dependent random distributions and
unordered-container iteration. Per-layer streams derive from the seed and
stable layer ID, so reordering unrelated layers does not reseed existing marks.
Tone redistribution can still change geometry when a pass is added.

The core computes content hashes from canonical active plane samples, dimensions
and identifiers; padding is excluded and signed zero normalized. Reject NaNs and
infinities. The preparation hash also covers all preparation settings and the
algorithm revision; the recipe hash covers preparation plus engraving settings.
The geometry hash covers ordered layers and final numeric geometry. Paint and
placement have separate downstream cache keys. The adapter records original
file hashes and decoding/color-conversion versions alongside these core hashes.
Its numeric JSON receipts use binary64 round-trip precision, include every
resolved tone/engraving setting, and use the exact binary64 physical width in
cache identity. Two widths that share the same displayed decimal label retain
separate artifacts. The driver replay regression covers this boundary.

Promise byte-repeatability within a pinned implementation/toolchain and numeric
environment. Across compilers/architectures, test geometric and raster
tolerances; do not promise universal floating-point identity. Persist resolved
geometry when exact future reproduction matters. Color changes reuse that
geometry but can change perceived contrast and require visual review.

Named `/1` algorithms and `_v1` presets never silently change their output
contract. New behavior gets a new revision; unknown revisions are rejected.
JSON recipes materialize defaults and use stable string names. Recipe JSON
references external images/masks by content hash; loading stays in adapters.
This header-only library promises an explicit source/schema migration policy,
not binary ABI stability. Avoid positional aggregate initialization in examples
so additive settings do not force call-site rewrites.

## Implementation and acceptance

Core tests cover padded rows and canonical hashing,
background isolation, source-pixel holes, independent footprint membership,
white input, invalid values, edited-preparation rejection, deterministic replay,
recoloring, physical-size regeneration, resource failure and SVG escaping.
GCC and Clang C++20 warning-as-error checks pass, along with standalone headers,
two-translation-unit linkage, the installed consumer and ASan/UBSan. LeakSanitizer
is disabled because it cannot run under this environment's ptrace wrapper.

The stage 2 gallery
contains the twenty vector compositions and actual-size portrait, pattern,
centering and palette PDFs. The portrait proof compares stipple-only, hatch-only, hatch-led
and stipple-led recipes on a clear face, both heads from a pair and a covered face.
Source/mask comparisons and prepared tone/protection/flow PNGs accompany the
persisted SVG geometry and receipts. Original photographs remain unchanged.

The image-derived flow is a 2D heuristic, not recovered facial surface geometry.
Some dark sources retain `TONE_UNDERRUN` warnings, especially stipple-heavy
recipes whose minimum gaps limit density. These warnings remain in receipts;
technical admission does not establish an artist's likeness assessment or a
physical print result. The public API is versioned source compatibility, not a
binary ABI promise. Strict JSON serialization remains a future extension.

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
[portrait/print edition map](../visual_workflow/tool_portrait_print.md).

<a id="banknote-contract"></a>

### Tapered cut contract

`tensor-flow/1` preparation and `engraving-stipple-hatch/3` synthesis retain the owned
`prepare -> resolve -> render_svg` interface. The third revision
emits filled vector cuts, circles and a two-direction shadow mesh. Optional
feature contours follow high-contrast sections of the source darkness field.
No face detection, anatomical reconstruction or style-transfer model is used.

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

The source adapter supplies oriented linear luminance, an explicit membership
mask and optional protection/direction planes. Existing factual photograph
crops and masks are reused; old tone and composition recipes are not used.
The adapter resolves 1.5th and 98.5th percentile grayscale levels inside the
mask, records the numbers, then applies the selected contrast and gamma.
Source files remain unchanged.

<a id="banknote-controls"></a>

### Tapered cut controls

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

The engine normalizes the dot, line and crosshatch (DLH) weights by their
positive sum. **33/33/33 gives equal thirds**. The mixtures 100/0/0,
0/100/0 and 0/0/100 select the pure modes.
All-zero and nonfinite mixtures are rejected. These are tone weights, not
percentages of mark counts or a promise of exact final ink-area fractions.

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

The first width study shows that pure dots remain identical as the line cap
changes. Pure lines and line-led mixtures respond visibly to tighter caps.
Some wider caps are inactive because requested local cuts are already thinner;
unchanged geometry is a useful result. Pure hatching reads as selective dark
features rather than a complete tonal portrait. The expanded grid lets the
reviewer judge whether contour accents restore those features without making
the surrounding strokes excessively curved.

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

Geometry remains deterministic within the pinned binary/numeric environment,
paint-independent and generated at its final physical width. The source-pixel
mask admits complete marks, including contours; no raster mask is hidden in
the SVG. Exact capsule envelopes enforce within-pass clearance. Different mark
passes may cross, and a shared sampled union ceiling limits their combined ink.
Long rejected cuts undergo bounded bisection to retain admissible portions.
Preparation, graph tracing, spatial indices, geometry and SVG output obey
resource limits; no partial success is returned after exhaustion.

Contour emphasis and flow are now implemented. Solid shadow masses remain a
separate possible extension, not an implied capability. Whole-sheet tension,
moire phase, negative-space placement and palette roles are composition controls
in the stage 3 recipes. Physical survival of the 0.055 mm cuts, 0.03 mm gaps,
RGB neon colors and duplex alignment remains a printer-proof task.

### Review findings

The 124 cases produce 103 distinct geometry hashes. Pure dots are unchanged
across the four line-width caps, while pure lines respond to the cap. Straight
and restrained flow expose a different visual rhythm from full tensor flow;
the source contours remain independently adjustable.

In the high-contrast, equal-DLH restrained-flow comparison, contour emphasis
0, 0.5 and 1 admits 0, 254 and 304 contour marks. Independently rasterized
union areas are 139.70, 147.43 and 153.98 mm². These are observations for P12-2
at 32 mm, not universal response curves. The added edges clarify glasses and
mouth boundaries. Pure hatching remains deliberately sparse in highlights,
especially on the brightly covered transfer source.

The twenty-pair review includes five contextual applications of equal DLH,
contrast 1.65, contour 0.5, follow 0.25, turn 0.045 and a 0.140 mm line cap.
Their composition settings vary; use the controlled parameter proofs to judge
individual portrait controls. Completion and verification evidence is recorded
in the [session document](sessions/20261114.guilloche_anniversary_24_stage_3.md)
and artifact validation.
