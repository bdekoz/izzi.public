# Generative pattern families

Izzi draws patterns from parameterized curves, scalar fields, tile topology and projected geometry. Start with the form you want to draw. The family guides give its inputs and examples, and the gallery below shows how changing parameters changes the result. [Visual-tester gallery](#visual-tester-gallery) · [Form and composition workflows](development/examples-workflows.md)

## Choose a pattern

| Form | Construction and source | Guide or example |
| --- | --- | --- |
| Wave | Hamonshū draws graphic water from three volumes of source motifs. Beach Features draws eight forms left in sediment. | [Wave family](generative_patterns/wave.md) · [Hamonshū catalogue](generative_patterns/wave-hamonshu.md) · [Beach Features API and plate](generative_patterns/wave-beach-features.md) |
| Guilloche and engraving | Author contours, directed waves, basketweave, hobnail, flinqué, indexed cuts, eccentric centerlines, braids or relief ruling. [Guilloche API](https://bdekoz.github.io/izzi.public/docs/html/izzi-svg-guilloche_8h.html) · [Engraving API](https://bdekoz.github.io/izzi.public/docs/html/namespaceizzi_1_1engraving.html) | [Core guilloche](generative_patterns/guilloche.md) · [Expanded field examples](generative_patterns/guilloche-expanded-field.md) · [Native pattern comparisons](#native-guilloche-patterns) |
| Organica | Shared controls for plants, foliage, corals and anemones. [Native compositions](html/izzi-svg-guilloche_8h.html) | [Foliate and botanical examples](#foliate-and-botanical-forms) · [Reef examples](#reef-forms) · [Organica catalog](generative_patterns/organica.md) |
| Islamic geometric fields and bounded tilings | The arabesque API supplies periodic grilles and rosettes and a finite five-tile girih example. Bounded girih subdivision, Penrose P3 and Ammann–Beenker patches preserve source tiles when clipped to windows and triangular nets. [Arabesque and patch authoring](https://bdekoz.github.io/izzi.public/docs/html/izzi-svg-guilloche_8h.html) · [Tiling API](https://bdekoz.github.io/izzi.public/docs/html/namespaceizzi_1_1tiling.html) | [Illustrated study and accepted API](generative_patterns/islamic-geometry.md#accepted-izzi-api) · [Editable patch example](../examples/islamic-geometry/patch-scene.json) |
| Muqarnas | Tiered niche cells, connecting facets and pendants build recessed iwan and dome forms. [Muqarnas API](https://bdekoz.github.io/izzi.public/docs/html/namespaceizzi_1_1guilloche_1_1muqarnas.html) | [Native review and reference studies](visual_workflow/tool_guilloche.md) |
| Radial and triangular geometry | Radial gradients and fills, triangle packings and contours, spherical edge paths and selectively folded nets. [Triangle-fill API](https://bdekoz.github.io/izzi.public/docs/html/namespacesvg_1_1triangle__fills.html) | [Radial guide and projected triangles](generative_patterns/radial.md#triangle-fills) |
| Moiré, surface tension and edge tension | Interfering gratings, scalar-field contours and paired cubic bundles use different geometry and controls. | [Moiré](generative_patterns/moire.md) · [Surface tension](generative_patterns/surface_tension.md) · [Edge tension](generative_patterns/edge_tension.md) |
| Harmonograph, Grignani and roulette curves | Damped oscillators, ribbons and ripples, and rolling-circle paths. | [Harmonograph](generative_patterns/harmonograph.md) · [Grignani](generative_patterns/grignani.md) · [Roulette](generative_patterns/roulette.md) |
| Text overlays and keyframes | Danmu places moving comments over an image. The keyframe API resolves seeded, discrete compositions with route-derived framing. | [Danmu](generative_patterns/danmu.md) · [Keyframes](generative_patterns/keyframes.md) |
| Lenticular export | Interlace authored views at a specified physical pitch, orientation and raster resolution. [Lenticular API](https://bdekoz.github.io/izzi.public/docs/html/izzi-svg-lenticular_8h.html) | [Export and calibration packets](#lenticular-export-and-calibration) |

## Examples and checks

Run `make examples-triangles` for the triangle studies, `make geometry-check` for mesh, fold and tiling contracts, and `make guilloche-check` for the guilloche and tiling renderers. The family guides below retain their worked examples and visual comparisons. [Build targets](building.md) · [Pattern directory](generative_patterns/index.md) · [Core API reference](https://bdekoz.github.io/izzi.public/docs/html/index.html)

The Dutch Stage 7 font test also compares the rebuilt OTF and specimens byte for byte. The December review reproduced them with fontTools 4.62.1, Shapely 2.1.2 (GEOS 3.13.1), NumPy 2.0.2 and Pillow 12.3.0 on Python 3.11.13. The system environment with Shapely 2.2.0 produced different outline coordinates. CMake's `Python3_EXECUTABLE` selects the interpreter for that test. Font sources and recipe · Reproduction test

## Visual-tester gallery

Each preview comes from the C++ example in its row. The grids show parameter
sweeps. For examples that generate a set of plates, the preview shows one named plate.

| Family | Example and coverage | Types and functions used | Preview |
| --- | --- | --- | --- |
| Hamonshū | [Curvature grid](../examples/curves-hamonshu.cc) of 13 curated motifs × seven curvature ratios | `svg::hamonshu::motif_config`, `pattern_spec`, `pattern_box` | ![Hamonshū curated motif parameter grid](generative_patterns/images/hamonshu.png) |
| Guilloche | [46 review SVGs](../examples/guilloche-plates.cc), [261 capability plates](../examples/guilloche-capability-plates.cc) and [173 native studies with two lenticular packets](#native-guilloche-patterns) | `izzi::guilloche::composition_spec`, `plate_spec`, `scene_spec`, `render_profile`, `pattern_class`, `pattern_family` | ![Guilloche data-orbit experimental plate](generative_patterns/images/guilloche.png) |
| Moiré | [28 plates](../examples/moire-plates.cc), with ten base scenes and six each for M1, M2 and M3 | `izzi::moire::scene_spec`, `family_spec`, `layer_spec`, `render_profile` | ![Moiré linear close-beat plate](generative_patterns/images/moire.png) |
| Surface tension | [Contour plates](../examples/surface-tension-plates.cc), with ten base scenes, three S1 plates (`--s1`) and five S2 plates (`--s2`) | `izzi::surface_tension::scene_spec`, `contour_layer_spec`, `render_profile` | ![Paired-drop contours fitted to the surface-tension plate](generative_patterns/images/surface-tension.png) |
| Radial | [Gradient variants](../examples/radial-gradient-variants.cc) and a [labeled Kusama orbit](../examples/radial-graph-kusama-1.cc) | `svg::radial_gradient`, `svg::kusama_ids_per_uvalue_on_arc()` | ![Radial gradient parameter variants](generative_patterns/images/radial-gradient-variants.png) ![Kusama radial orbit](generative_patterns/images/radial-kusama.png) |
| Damped harmonograph | [Interval and drift grid](../examples/curves-harmonic-4.cc) and [triple harmonograph](../examples/curves-harmonic-3.cc) | `generate_damped_harmonograph()`, `generate_triple_harmonograph()` | ![Damped harmonograph parameter explorer](generative_patterns/images/harmonograph-parameter.png) ![Triple harmonograph explorer](generative_patterns/images/harmonograph-triple.png) |
| Grignani | Six-by-six [ripple](../examples/curves-grignani-2.cc) and [rolling-ribbon](../examples/curves-grignani-1.cc) grids | `svg::ripple_config`, `svg::ribbon_config` | ![Grignani ripple parameter grid](generative_patterns/images/grignani-ripple.png) ![Grignani rolling-ribbon parameter grid](generative_patterns/images/grignani-ribbon.png) |
| Roulette | [Rolling-curve grid](../examples/curves-roulette.cc) of 11 rolling geometries × nine tracing-point distances | `svg::trochoid_config`, `svg::roulette_config`, `svg::roulette_kind` | ![Roulette curve parameter space](generative_patterns/images/roulette.png) |

The three named previews are `variant-data-orbit-experimental.svg`,
`moire-01-linear-close-beat.svg` and `surface-tension-01-paired-drops.svg`.
Run `python3 scripts/render-pattern-guide-previews.py --check` from the
repository root to compare all eleven images with fresh renders. Omit
`--check` to update changed images. The script uses a C++20 compiler,
Inkscape, ImageMagick and Pillow.

For ways to arrange these forms, see [Combinatorics & Composition](composition.md).
Compare the [Dutch panel](generative_patterns/guilloche.md#stage-6--rectified-dutch-security-panel)
and [scalloped medallion](generative_patterns/guilloche.md#stage-7--scalloped-medallion-and-scroll-frame)
to see which parts turn and which stay in register. [Build the local review](development/examples-workflows.md#dutch-stage-7-focused-review)

## Native guilloche patterns

The expanded field guide pairs eight editable scene files with a layered 22 × 17 inch print comparison of indexed cuts, eccentric lace, interlace, spatial ink and relief ruling. [Authoring guide and examples](generative_patterns/guilloche-expanded-field.md)

These constructions are implemented in the native C++ geometry, JSON
authoring, profiles and graph adapters. **Foliate** means vines,
scrolls and vegetal forms; **arabesque** means Islamic geometric patterns.

Jump to [contours and waves](#positive-contours-and-directed-waves),
[basketweave and hobnail](#basketweave-and-hobnail),
[flinqué](#flinqué-engraving-aperture-and-finish),
[foliate and plants](#foliate-and-botanical-forms), [reef forms](#reef-forms),
[Islamic geometry](#islamic-geometric-arabesque),
[water and optical controls](#water-forms-and-optical-controls), or
[lenticular export](#lenticular-export-and-calibration). The later
[film studies](#film-studies-and-review-4--2026-09-29) have their own review
and delivery record.

Select a comparison sheet to see its larger rendering. The native gallery
contains 173 SVG studies, with 320- and 96-pixel previews, plus two lenticular
export packets. Individual plates have editable JSON wherever the example
uses scene authoring. [Native gallery](generative_patterns/guilloche-enrichment/index.html)
The [manifest](generative_patterns/guilloche-enrichment/manifest.json) records path and point
counts; [artifact hashes](generative_patterns/guilloche-enrichment/artifact-hashes.json) identify
the generated files. The original
[research sketches](development/sessions/20260928.meta_guilloche_studies/optical-lab.html)
show how the optical studies began.

| Review group | Contents |
| --- | --- |
| Core | Five families × three symmetry settings × two densities, three legacy controls and three directed waves: 36 plates. |
| Arabesque | Construction and finished ornament for star8, hex6 and a finite five-tile girih10 patch: six plates. |
| Flinqué | Lotus, swirl and eccentric engraving, bare and finished, plus legacy rays: seven plates. |
| Botanical | Seven structure/detail pairs (14 plates), eight cannabis growth-stage plates, 16 leaf variations, two bud and stem details, four papyrus clump studies, ten plant-count studies and ten mixed compositions. |
| Reef | Eight coral and two anemone structure/detail pairs: 20 plates. |
| Water | Seven source-crop/interpretation pairs plus eight one-parameter comparisons. |
| Optical | Six effect/control pairs: 12 plates. |
| Additional controls | Diagonal basketweave, six plant/foliate attachment variants and six deformation frames. |
| Lenticular | Separate two-view and four-view export packets, outside the plate count. |

### Film studies and Review 4 — 2026-09-29

The main film uses 89 plates and the moiré and visual illusion companion
uses 23. The [production record](development/sessions/20260929.meta_guilloche_2.md)
lists the selections. The [revision ledger](development/sessions/20260929.meta_guilloche_2.md#human-review-revisions--29-september-2026)
compares the plant, coral and architectural studies. [Rebuild and verify the review](visual_workflow/tool_guilloche.md#native-sources-and-review)

Reference-led native recipes in
[izzi-svg-guilloche-meta.h](html/izzi-svg-guilloche-meta_8h.html), under
`izzi::guilloche::meta`, supply Japanese wisteria, revised vines and plants,
dimensional coral, separate mosque wall/coffer studies, and Ponzo,
Poggendorff, Hering, Wundt and Kanizsa constructions. The bridge
meta-guilloche-native.cc reads
`izzi.meta-guilloche-recipe/1` production recipes. These recipe IDs are
separate from the generic scene JSON preset and optical-treatment enums.
Peripheral drift and the existing optical, moiré and lenticular selections
join the companion reel.

In each ten-second clip the artwork expands and travels offscreen, leaving
only ivory for its last eleven native frames. The [rendering workflow](visual_workflow/tool_guilloche.md)
covers the exit check and film delivery.

### Build and author

The generator uses the public headers and strict scene reader. From the
repository root:

```sh
CCACHE_DISABLE=1 CMAKE_BUILD_PARALLEL_LEVEL=2 make guilloche-check
make guilloche-enrichment-review
# Rebuild the checked-in gallery:
build/cmake/tests/izzi_guilloche_enrichment_plates \
  docs/generative_patterns/guilloche-enrichment .
python3 scripts/render-guilloche-enrichment-review.py \
  --root docs/generative_patterns/guilloche-enrichment
```

`make examples-forms` builds control and temporal comparisons for registered
native patterns. `make examples-composition` builds authored wild scenes and
crossovers. The standalone enrichment plates and interactive controls remain
available through the commands above.

The raster step needs CairoSVG, Pillow and DejaVu Sans. Individual native
SVGs and JSON documents do not require those tools. The generator is
[guilloche-enrichment-plates.cc](../examples/guilloche-enrichment-plates.cc).

{% raw %}
```cpp
#include <izzi-svg-guilloche.h>
#include <iostream>

int main()
{
  using namespace izzi::guilloche;
  organic_spec leaf;
  leaf.preset = organic_preset::ginkgo;
  leaf.span = 280;
  leaf.detail = 2;
  scene_spec scene;
  scene.id = "ginkgo-study";
  scene.title = "Ginkgo fan and branching veins";
  scene.width = scene.height = 320;
  scene.plates = {{"ink", "#202B2E", .7, 1,
                   blend_mode::source_over, {}, 0}};
  scene.compositions = {make_organic({160, 160}, leaf)};
  std::cout << render_svg(scene);
}
```
{% endraw %}

For geometry-only JSON, use `content.kind: "none"` and
`layout.include_radial_field: false`. An accessible label remains required.
The radial-field default is still true for older documents. See a complete
[ginkgo document](generative_patterns/guilloche-enrichment/json/ginkgo-detail.json), rather than
treating the top-level `pattern` metadata as a geometry selector.
`canvas.transparent: true` omits the background rectangle.

| C++ builder | JSON geometry kind | Actual profile reduction |
| --- | --- | --- |
| `make_lobed_contour` | `lobed_contour` | Ring count and bounded sampling. |
| `make_directed_wave` | `directed_wave` | Repeated rows. |
| `make_basketweave` | `basketweave_field` | Strands within each band. |
| `make_hobnail` | `hobnail_field` | Inset contours. |
| `make_organic` | `organic_field` | Branches and internal detail. |
| `make_engraved_flinque` | `flinque`, explicit `engraving` | Engraved rings. |
| `make_arabesque` | `arabesque_field` | Cell counts, pitch, grille or rosette repeats, girih strapwork and mosaic fill. |
| `make_tiling_patch` | `tiling_patch` | Bounded girih and multigrid fields with a world window, fine-edge pitch and selectable ink. |
| `make_water` | `water_field` | Line density and bounded sampling. |
| `make_optical_study` | `optical_field` | Texture pitch. |

Graph synthesis has explicit cases for all new families. Its selectors
include `organic_form`, `engraving`, `arabesque`, `water_form` and
`optical`; each selects actual geometry. The historical latent-image and
Dutch-family fallbacks in this adapter remain documented in
[guilloche.md](generative_patterns/guilloche.md). Direct scene builders are available separately.

### Coordinates, topology and resource contracts

Unless a field says otherwise, lengths are SVG drawing units and angles
are radians. Geometry is constructed locally, deformed, then registered and
rotated with its plate. Open strokes retain explicit endpoints; closed
sampled paths repeat their first point exactly. Junctions at petioles,
branches and geometric edge ports are intentional contacts.

The default scene budget remains 20,000 paths, 2,000,000 points and 64 MiB
of estimated SVG. Checked counts run before sampled point allocation.
Basketweave/hobnail and ordinary organic construction use exact counts;
interlaced arabesque and water braids use conservative fragment bounds.
Clip definitions and finish shapes count too. Optical fills are explicit
polygons; transparent interlace uses missing lower-stroke intervals.

Sampling is a geometric approximation, not a guarantee that dense ink
remains separated after rasterization. Review both output sizes and choose
stroke width, density and scale together. The deliberately dense limit
plates expose merged strokes at 96 pixels; they are exploration limits.

### Positive contours and directed waves

[![Contours, hobnail, foliate, arabesque, basketweave and directed-wave comparisons](generative_patterns/guilloche-enrichment/sheets/core-96.png)](generative_patterns/guilloche-enrichment/sheets/core-320.png)

The contour is
`r(theta) = R * (1 + sum(a[k] * cos(k*theta + phase[k])))`.
It supports up to eight integer modes, frequencies 1–64, and
`sum(abs(a[k])) <= .45`. Thus radius remains positive. Related rings share
one angular profile and ordered positive radial scales, preserving nesting.
Ring-specific phase, rotation, normal offsets and jitter are rejected for
this construction. Radial spacing is not the Euclidean distance between
neighboring segments on steep lobes.

Samples must be at least 16 times the highest mode and at most 16,384.
Independent mode phases and unequal amplitudes change intrinsic symmetry.
A translation or color change does not. This positive contour differs from
a center-crossing mathematical rose. Integer angular modes follow the
[Fourier-series vocabulary in NIST DLMF §1.8](https://dlmf.nist.gov/1.8).

Directed waves extend harmonic waves with an amplitude envelope and a
quadratic phase term. Zero envelope/chirp uses the old evaluation path.
Envelope magnitude is at most .9; the instantaneous phase derivative must
stay positive. The sample floor accounts for the highest harmonic and
chirp. Rows share the same curve and fixed displacement.

### Basketweave and hobnail

[![Diagonal basketweave](generative_patterns/guilloche-enrichment/sheets/basketweave-96.png)](generative_patterns/guilloche-enrichment/sheets/basketweave-320.png)

Basketweave alternates crossing ownership by row/column parity. Upper
bands continue; lower bands split around the upper width, ink width and
clearance. Repeating fields require even row and column counts. The same
construction supports diagonal rotation and multiple plates without
background-colored patches. Rows/columns are bounded at 512 and strands
at 16; field budgets usually constrain large combinations sooner.

`basketweave_spec::width_ratios` accepts one through four positive, finite
multipliers of `band_width`. Scene JSON uses the optional field
`"width_ratios": [1, 1.5, 2, 3]` inside the basketweave object. The sequence
cycles across bands, with the vertical sequence offset by one position;
crossing gaps use the actual upper-band width. Each ratio must satisfy
`band_width * ratio + 2 * (plate.stroke_width + clearance) < pitch`.
Omitting the field retains the uniform `{1}` default, which the
JSON writer also omits. The film review compares `[1]`, `[1, 2]`,
`[1, 1.5, 2]` and `[1, 1.5, 2, 3]`; selected width studies use three widths.

Hobnail emits each long grid boundary once, four cell ridges, and 0–32
inset square contours per cell. This preserves shared edges and recognizable
faceting in monochrome. Rotation makes the square field read as diamonds.

### Flinqué: engraving, aperture and finish

[![Lotus, swirl and eccentric engraving, bare and finished](generative_patterns/guilloche-enrichment/sheets/flinque-96.png)](generative_patterns/guilloche-enrichment/sheets/flinque-320.png)

The legacy `rays` selector and `make_p3_flinque` remain unchanged.
`lotus` uses twelve-lobed nested engraving; `swirl` twists a nested field
by its physical radius; `eccentric` progressively offsets ring centers.
All three also supply related ribs. Ring count is 2–256 and samples are
256–8192. A separate circular aperture clips the engraving, while tint and
opacity control the finish.

For the new JSON selectors, `aperture_radius` is an absolute drawing-unit
radius. The old ray controls, including the fractional `overlay_radius`,
cannot be mixed with them. The watch-source cues are documented in the
[Bovet/Patek study](development/sessions/20260928.meta_guilloche_survey.md#d-three-flinqué-extensions--engraving-plus-finish).
These are original procedural interpretations of engraving vocabulary.

### Foliate and botanical forms

#### Saguaro growth

The [lifespan plate](generative_patterns/saguaro-growth.md#from-30-to-300-years)
follows one ordinary Saguaro from **30 to 300 years** at a
common scale. The young column at left has an enlarged detail. The first
buds appear at 70 and the oldest plant carries six upright arms.

[![One Saguaro at ages 30, 50, 70, 86, 150 and 300 on the same ground line](generative_patterns/saguaro-growth/lifespan.png)](generative_patterns/saguaro-growth/lifespan.png)

Read down each column to compare [ordinary and cristate crowns](generative_patterns/saguaro-growth.md#ordinary-and-cristate-crowns)
at the same age. Read across to follow each specimen from 30 to 300
modeled years. The two rows share a seed, scale and six-arm limit. The
enlarged tips show the first difference on the young, unbranched columns.

[![Ordinary and cristate Saguaro crowns at ages 30, 90, 150, 225 and 300, with enlarged views of the young tips](generative_patterns/saguaro-growth/adult-crowns.png)](generative_patterns/saguaro-growth/adult-crowns.png)

The Old Granddaddy study draws the same 52 arms in color and engraving.
Fourteen grow from the trunk and 38 from older arms. The enlarged forks show
where a nearer stem hides the ribs behind it. [Study and photograph](generative_patterns/saguaro-growth.md#old-granddaddy) · [Editable 300-year specimen](../examples/generative/saguaro-growth/old-granddaddy.json)

[![Old Granddaddy at 300 modeled years, in color and engraving, with a detail of the lower forks](generative_patterns/saguaro-growth/old-granddaddy.png)](generative_patterns/saguaro-growth/old-granddaddy.png)

For earlier growth, follow the first arm buds in 17 annual views or compare
three plants of the same age with different branching histories.
[Annual crown sequence](generative_patterns/saguaro-growth.md#sixteen-years-at-one-crown) · [Branching at age 95](generative_patterns/saguaro-growth.md#same-age-different-branching-histories)

#### Leaves, stems and flowers

The nine-culm papyrus and full-flower cannabis at left use the detailed,
photograph-based drawings. Compare the rays spreading from each papyrus head
and the flowering shoots attached at cannabis stem nodes with the folds at
the growing tip of the Saguaro. [Papyrus scene](generative_patterns/guilloche-enrichment/json/papyrus-9-culms-detail.json) · [Cannabis scene](generative_patterns/guilloche-enrichment/json/cannabis-full-flower-detail.json) · [Cristate engraving recipe](../examples/generative/saguaro-growth/cristate.json)

[![Nine-culm papyrus, full-flower cannabis and enlarged color and engraved views of a cristate Saguaro tip](generative_patterns/saguaro-growth/botanical-details.png)](generative_patterns/saguaro-growth/botanical-details.png)

The seven pairs below compare outlines and internal linework. Both Saguaro
plates use the same 300-year-old ordinary specimen and differ only in detail.
[Editable outline](generative_patterns/guilloche-enrichment/json/saguaro-structure.json) · [Editable engraving](generative_patterns/guilloche-enrichment/json/saguaro-detail.json)

[![Structure and detail for feather palm, fan palm, ginkgo, cannabis, papyrus, a 300-year-old Saguaro and willow](generative_patterns/guilloche-enrichment/sheets/botanical-96.png)](generative_patterns/guilloche-enrichment/sheets/botanical-320.png)

Foliate supplies running vines, tangent-attached scrolling branches and
palmettes. A running vine can select `interlace: true` for two crossing
stems with alternating underpass fragments; it shares the basketweave
interval splitter. Leaf bases attach to stems away from underpasses.
Other branch/leaf junctions remain contacts, not weave crossings.

[![Cannabis leaflet counts, three papyrus stems, running vine, palmette and interlaced vines](generative_patterns/guilloche-enrichment/sheets/attachments-96.png)](generative_patterns/guilloche-enrichment/sheets/attachments-320.png)

Common controls are `span`, `branches` (3–32), `detail` (0–4),
`samples` (24–512), bounded `asymmetry`, `rotation` (−2π through 2π radians)
and a deterministic `seed`.
Silhouettes and attachments remain when detail is reduced. Narrow willow
blades suppress minor veins when their drawing-unit width is too small.

| Preset | Distinguishing structure |
| --- | --- |
| Feather palm | Curved rachis with attached pinnate blades. |
| Fan palm | Divided fan perimeter and radiating veins. |
| Ginkgo | Continuous notched fan with branching veins. |
| Cannabis | Three, five, seven or nine leaflets; `leaf_form` selects `natural`, `slender`, `broad` or `folded`, with independently varied blade breadth, taper, curvature, rolled tips, unequal margins, directional teeth and branching veins. `growth_stage` selects an isolated `leaf` (default), `vegetative`, `early-flower`, `full-flower`, or `late-flower` plant. `plants` selects 1–5 whole plants, each with its own seed, height and branch count. |
| Papyrus | One through twelve culms rooted across neighboring clumps, with upright, spreading, bent and emerging heads. The count study shows one through five, the paired overview uses seven, and the detailed clump has nine. |
| Saguaro | A ribbed column or a folded cristate crown, illustrated from 30 to 300 years. Plant age, first-arm age and lifetime arm limit vary independently. The Old Granddaddy study shows 52 arms in color and engraving. [Saguaro growth study and editable examples](generative_patterns/saguaro-growth.md). |
| Willow | Drooping branchlets with separate narrow leaves. |

The catalog sheet also shows the color forms. The engraved willow has hanging
branchlets, while the dappled willow sends pink-tipped shoots upward. Wisteria
hangs in long racemes. The sheet records the current drawings of the 13 forms
outside the cannabis, papyrus and Saguaro studies. The botanical audit lists
proposed revisions for each.

[![Thirteen native botanical forms, including engraved and color palms, two willow habits, wisteria and foliate ornament](generative_patterns/botanical-v4/audit-baseline.png)](generative_patterns/botanical-v4/audit-baseline.png)

The [November 7 botanical revision](development/sessions/20261107.botanical_papyrus_cannabis_v2.md)
evaluates 61 local reference photographs and includes before/after proofs.
Cannabis whole-plant stages use `branches` for primary branches (3–32).
Flowering stages add unequal side shoots which branch again, with small
flower groups along their axes, forks and tips. Open, compact and elongated
structures vary within the same plant. Their
silhouettes remain at `detail: 0`, while higher detail adds pointed bracts,
paired fine filaments, stem ridges and branch junctions. The JSON/native
`flower_fullness` control (0.65–1.6, default 1) changes flower-group breadth
and supporting-shoot spread independently of stage. The growth studies use 16 primary branches and the 1–5 count studies use 12
before per-specimen variation, twice the preceding counts. Primary shoots
are projected around the main axis, including short central projections.
Leaves attach directly to main-stem nodes, and flowering stages carry
flower groups at those same nodes up toward the apex. Natural plant foliage
mixes broad, slender and folded fans at different sizes and angles, with
fewer leaflets on small upper leaves. The late-flowering drawing reduces broad foliage and enlarges
flower clusters. The four drawings use discrete stages.

[![Cannabis vegetative and flowering stages, each with structure and detail](generative_patterns/guilloche-enrichment/sheets/cannabis-growth-96.png)](generative_patterns/guilloche-enrichment/sheets/cannabis-growth-320.png)

[![Cannabis leaf forms and leaflet counts](generative_patterns/guilloche-enrichment/sheets/cannabis-leaves-96.png)](generative_patterns/guilloche-enrichment/sheets/cannabis-leaves-320.png)

`growth_stage` values other than `leaf` require
the cannabis preset. Non-default `leaf_form` and `flower_fullness` also
require cannabis. Values of `plants` greater than one require a whole-plant
stage; `organic-cannabis-stand` exposes this in the native catalog, with
6–12 primary branches per plant (default 12). Its combined dense settings
remain within the default resource budget. Papyrus
uses `branches` rays in each of three depth layers
for open heads; emerging heads have three narrow blades. Detail adds
terminal forks and spikelets without changing culms or primary rays.

[![Five- and nine-culm papyrus clumps in outline and detail](generative_patterns/guilloche-enrichment/sheets/papyrus-stands-96.png)](generative_patterns/guilloche-enrichment/sheets/papyrus-stands-320.png)

[![One through five full-flower cannabis plants and papyrus culms](generative_patterns/botanical-wild/counts-1-5.png)](generative_patterns/botanical-wild/counts-1-5.png)

The [stem attachment comparisons](generative_patterns/botanical-axis/comparison-320.png)
show the correction from a bare central scaffold to direct stem leaves,
central shoots and nodal flowers.
The [branch and root density comparisons](generative_patterns/botanical-density/comparison-320.png)
show the fuller branching, individual rolled leaf tips and spread papyrus roots.
The [branching comparisons](generative_patterns/botanical-branching/comparison-320.png)
preserve the earlier enclosed-bud drawings for direct comparison. Enlarged
[bud and stem studies](generative_patterns/guilloche-enrichment/sheets/cannabis-details-320.png)
show details that cannot be read in a 96 px whole-plant preview.

#### Frames, borders and vignettes

A vine frame meets at palmette corners around a rosette. A repeating ginkgo
border sits above two wave fields. In the third panel a feather-palm and
ginkgo spray tapers beside a medallion. The botanical ornaments and their
companion patterns are separately editable in the scene.
[Editable placement study](generative_patterns/botanical-v4/placement-study.json)

[![Interlaced vine frame around a rosette, repeated ginkgo border over waves, and corner foliage beside a medallion](generative_patterns/botanical-v4/placement-study.png)](generative_patterns/botanical-v4/placement-study.png)

The [ten wild botanical interference plates](generative_patterns/botanical-wild/index.html)
combine both species with triangular and oval guilloche, arches, skewed
lattices, nested engraving, optical interference and decorative borders.
Plates 05 and 08 send whole branching specimens radially outward; plate 02
follows an oval with a tangential garland. The remaining arrangements vary
height, stage, root spacing and lean along triangles, arches and borders.
The local review provides independent 1–5 count sliders, 1280 px previews,
SVG exports and authored scene JSON. Rotations apply to complete native
plants, preserving their attachments. Dense line families merge into tonal
bands at thumbnail sizes; use the large previews to inspect the linework.

[![Ten mixed botanical, guilloche and moiré experiments](generative_patterns/botanical-wild/overview-320.png)](generative_patterns/botanical-wild/index.html)

Re-author the deterministic scene fixtures with
`python3 scripts/author-botanical-wild.py`, then run the normal native
enrichment generator. `python3 scripts/review-botanical-wild.py` exports the
large previews and count, branching and density comparisons. The scene fixtures remain
editable in `examples/generative/botanical-wild/`; no raster elements are
embedded in the native plates.

References explain morphology and construction rather than supply traced
contours: [UF palm structure](https://gardeningsolutions.ifas.ufl.edu/plants/trees-and-shrubs/palms-and-cycads/palm-leaf-structure/),
[NC State ginkgo](https://plants.ces.ncsu.edu/plants/ginkgo-biloba/common-name/ginkgo/),
[Florida hemp identification](https://ccmedia.fdacs.gov/content/download/96962/file/CIRCULAR-Hemp-01945.pdf),
[NC State papyrus](https://plants.ces.ncsu.edu/plants/cyperus-papyrus/),
[NPS saguaro](https://home.nps.gov/sagu/learn/nature/saguaro.htm) and
[NC State willow](https://plants.ces.ncsu.edu/plants/salix-babylonica/).
For attachment grammar and endpoint derivatives, see
[Algorithmic Botany](https://algorithmicbotany.org/papers/) and
[Shene's Bézier derivative notes](https://pages.mtu.edu/~shene/COURSES/cs3621/NOTES/spline/Bezier/bezier-der.html).

### Reef forms

[![Eight coral and two anemone structure and detail pairs](generative_patterns/guilloche-enrichment/sheets/reef-96.png)](generative_patterns/guilloche-enrichment/sheets/reef-320.png)

The eight coral presets are staghorn, lettuce, carnation, bubble, sun, fox,
grooved brain and sea fan. Staghorn/carnation use bounded branching depth
2–5. Lettuce removes hidden rear plate edges; bubble removes hidden arcs
between overlapping vesicles. Fox uses a continuous folded mantle. Sun
uses tubular cups and optional polyp tentacles. Brain coral uses rounded
winding valleys with related offset ridges, mapped into a massive colony.
Sea fan retains cross-connections and cycles.

Pink-tipped and saddle-carpet forms have separate **anemone** metadata.
The former uses long tentacles; the latter distributes short tentacles
across a folded disc. Structure/detail pairs keep the underlying attachment
layout visible. These are stylized morphological constructions, not
species-identification diagrams. See the
[reef source table](development/sessions/20260928.meta_guilloche_survey.md#coral-foundations-and-the-expanded-reference-set)
and [NOAA growth-form overview](https://oceanservice.noaa.gov/education/tutorial_corals/coral03_growth.html).

### Islamic geometric arabesque

The fifteen native panels show the Córdoba semicircle grille, Marrakech
rosettes, girih subdivision, Penrose P3 and Ammann–Beenker patches. The two
multigrid rows compare translated windows and their curved decoration.
[Implemented recipes and editable patch example](generative_patterns/islamic-geometry.md#accepted-izzi-api)

[![Fifteen native geometry panels comparing two periodic recipes and three bounded tilings](generative_patterns/islamic-geometry/native-patterns.svg)](generative_patterns/islamic-geometry/native-patterns.svg)

The study also pairs six architectural details from Marrakech, Granada and Córdoba with their redrawings and follows a Penrose field across an icosahedron net. The sheet below shows the three earlier star8, hex6 and girih10 recipes. [Islamic geometry revisited](generative_patterns/islamic-geometry.md)

[![Construction grids and geometric ornament for star8, hex6 and girih10](generative_patterns/guilloche-enrichment/sheets/arabesque-96.png)](generative_patterns/guilloche-enrichment/sheets/arabesque-320.png)

`resolve_arabesque_topology` exposes shared vertices, unique edges and
incident faces. `star8` and `hex6` are periodic square/hexagonal recipes.
`girih10` is a finite patch of the five equal-edge girih tile types:
decagon, pentagon, rhombus, elongated hexagon and bow tie. Its row/column
counts must both be one; it does not claim a quasiperiodic tiling.

Decoration connects matched edge-midpoint ports inside each face.
Girih uses paired directions at 54°/126° relative to the edge. Interlacing
splits the lower segment at interior crossings without breaking shared
ports. The construction switch exposes their tile graphs. Grid dimensions are
bounded at 32, samples at 64, and strap clearance at .06 of the pitch.

The Córdoba `semicircle_grille` decorates each unique square edge with a bar
and an alternating semicircle. The Marrakech `rosette16` places sixteen
closed petals and a satellite on a staggered lattice. Both have explicit period
vectors and rectangular-wrap checks. Bounded girih, Penrose and Ammann–Beenker
patches retain source IDs across clipping, including on unfolded triangular
meshes. [Native API, rendered examples and tests](generative_patterns/islamic-geometry.md#accepted-izzi-api)

The geometry follows the construction vocabulary in
[The Met's geometric-design activities](https://resources.metmuseum.org/resources/metpublications/pdf/Islamic_Art_and_Geometric_Design_Activities_for_Learning.pdf)
and [Lu–Steinhardt's girih paper](https://paulsteinhardt.org/wp-content/uploads/2023/01/LuSteinhardt2007.pdf).
The finite patch and its decoration are original implementations. For the
wider freeform problem, see [Lin–Kaplan](https://arxiv.org/abs/2301.01471).

### Shared asymmetry and motion

[![First, middle and last deformation frames](generative_patterns/guilloche-enrichment/sheets/motion-96.png)](generative_patterns/guilloche-enrichment/sheets/motion-320.png)

Triangular deformation composes two sinusoidal shears:
`x' = x + a*Px*sin(2*pi*y/Py + phase)`, then
`y' = y + b*Py*sin(2*pi*x'/Px + phase + .7)`.
Each shear has an explicit inverse, so the complete plane map is injective.
The angular alternative uses a positive radial multiplier and strictly
increasing angular map. Coefficient bounds include seeded variation.

Every shared point receives the same spatial map before plate transforms.
Periodic basketweave and arabesque require compatible periods in their
repeat lattice; unsupported angular deformation of those fields is rejected.
Underpass gaps use a conservative lower scale bound. Sampling still limits
the accuracy of the exported polyline approximation.

`motion_amount` varies coefficients continuously with a cosine envelope.
Seeds and path order stay fixed, and declared loop endpoints coincide.
Accessible-static companions remove this coefficient motion. The gallery
contains first/middle/last frames for basketweave and star8; these establish
geometric continuity, not a universal perceptual motion-safety claim.

### Water forms and optical controls

[![Seven graphic-water interpretations](generative_patterns/guilloche-enrichment/sheets/water-96.png)](generative_patterns/guilloche-enrichment/sheets/water-320.png)

[![Six optical effect and control pairs](generative_patterns/guilloche-enrichment/sheets/optical-96.png)](generative_patterns/guilloche-enrichment/sheets/optical-320.png)

Hamonshū supplies seven native water interpretations: currents, eddies,
arcs, crests, foam, braids and fans. The consolidated
[Hamonshū guide](generative_patterns/wave-hamonshu.md) documents their APIs,
geometry keys, parameters, legacy compatibility and source provenance,
alongside the complete three-volume graphic-water catalogue. It is the
reference for the next water-pattern revision.

| Optical treatment | Cue-removing control |
| --- | --- |
| Current interference | One of the two related wave fields. |
| Leaf interference | One of the two clipped fan fields. |
| Facet tones | Uniform tone on exactly the same polygons. |
| Café Wall | Aligned tile rows with unchanged mortar. |
| Peripheral drift | Symmetric luminance sequence on the same sectors. |
| Ouchi | A common texture orientation inside and outside the disc. |

These static effect/control pairs adapt the mechanisms discussed in
[Gregory's Café Wall paper](https://richardgregory.org/papers/cafe_wall/cafe-wall_p1.htm),
[Kitaoka–Ashida on peripheral drift](https://www.psy.ritsumei.ac.jp/~akitaoka/PDrift.pdf)
and [the Ouchi texture study](https://pubmed.ncbi.nlm.nih.gov/10768044/).
Tone/coordinate equality is testable; the strength of an illusion depends
on viewing scale and observer. No automatic animation is needed.
The [moiré guide](generative_patterns/moire.md#exact-straight-grating-reference) documents the
exact ideal straight-grating reference and the limits of curved-field
period estimates.

### Lenticular export and calibration

Include `izzi-svg-lenticular.h`, or `izzi-svg-lenticular-json.h` for strict
`izzi.lenticular-array/1` authoring. Resolve 2–8 registered source scenes
through `resolve_lenticular` or `resolve_lenticular_json`; export with
`render_lenticular_svg`, `render_lenticular_calibration_svg` and
`render_lenticular_diagnostic_html`.

Physical size is millimeters, pitch is lenses per inch (LPI), phase is
millimeters, and raster resolution is pixels per inch (PPI). PPI describes
image sampling, not printer-dot resolution. A vertical lens axis means
vertical strips whose view selection changes along x; horizontal changes y.
The period is `25.4/LPI` mm, with `N` globally positioned strips per period.
View order is an explicit permutation. Crop and aspect ratio are shared
across all sources. Source SVG IDs and local references are prefixed.

With a raster target, integer-grid mode requires integral strip widths,
phase and physical canvas dimensions in pixels. Fractional mode retains
globally computed vector boundaries and reports the maximum boundary
rounding error in pixels; it does not round and accumulate each strip width.
Fewer than one raster sample per strip is rejected. Budgets cover source
geometry, reusable definitions, clip rectangles, references and output size.

The [two-view packet](generative_patterns/guilloche-enrichment/lenticular-two/diagnostic.html)
uses 60 LPI, vertical strips and 600 PPI with five pixels per view strip.
The [four-view packet](generative_patterns/guilloche-enrichment/lenticular-four/diagnostic.html)
uses 59.7 LPI, horizontal strips and fractional sampling. Both include
source scenes, authored/resolved JSON, interlaced SVG and a nine-pitch
calibration sheet with a 25.4 mm ruler and registration marks. The browser
slider shows the software view assignment; it is not a lens simulation.

**Physical lens/print proof has not been performed.** Actual material needs
pitch measurement, true-size printing and phase/alignment adjustment.
See [DPLenticular prepress](https://dplenticular.com/technology/prepress-process/)
and [Triaxes pitch testing](https://triaxes.com/docs/Pitch-test-en/Description.html).
