# Beach Features

[Manual](../../../index.md) › [Patterns](index.md) › [Wave](wave.md)

Draw eight characteristic marks in sediment, from a row of cusp horns to a field of air vents. Each patch is a plan view with its own magnification. At zero incidence the water arrives from the bottom of the page. [Wave family](wave.md) · [C++ header](../../html/izzi-wave-beach_8h.html) · [Research and design decisions](../../development/sessions/20261211.wave_patterns_unified_v1_plan.md)

![Eight plan views showing cusp bays, dome shoulders, branching rills, a beach step, pinholes, ripple crests, swash limits and obstacle wakes.](images/wave-beach-features.svg)

## Draw a patch

```cpp
#include <izzi-wave-beach.h>

namespace beach = izzi::wave::beach;
beach::config s;
s.material = beach::sediment::shell_hash;
s.grain_mm = 1.6;
s.force = 0.75;
s.direction_rad = 0.25;
s.duration_s = 90;
const beach::pattern_box panel{0, 0, 320, 180};
auto patch = beach::make_geometry(beach::feature::rills, panel, s);
auto d = izzi::hamonshu::serialize_motif_geometry(patch);
```

`make_path(kind, box, settings)` returns the same SVG path data directly. For vector editing or motion, keep `patch.paths`. Each stroke has `points` and `closed`. The result also reports the sampled `bounds` and total `point_count`. The box uses left, top, right and bottom coordinates. Rotation takes place in page units about its center and may extend the ink beyond the box. Apply an SVG clip when the frame is a hard boundary. [Overview plate example](../../../examples/wave-beach.cc)

| Control | Default and domain | Effect on the drawing |
| --- | --- | --- |
| `grain_mm` | 0.35, range 0.063–16 mm | Median grain diameter (D50). Coarser settings space repeated marks farther apart, widen apertures or change the span of a front. |
| `material` | `quartz`, `shell_hash`, `volcanic` | Three drawing textures. Material changes local edge irregularity independently of D50. |
| `force` | 0.55, range 0–1 | Relative strength of a formative episode. Stronger forcing deepens cusp bays, lengthens wakes or increases relief, depending on the form. |
| `direction_rad` | 0, finite radians | Bearing of incoming swash, clockwise from page up. The entire local shore frame rotates with it. |
| `duration_s` | 60, finite seconds ≥ 0 | Exposure develops toward a fixed maximum. Zero force or zero exposure yields an empty patch. |
| `slope` | 0.10, range 0–0.5 rise/run | Changes projected runup or drainage reach for cusps, rills, steps, swash and backwash. |
| `seed` | 1, unsigned 32-bit integer | Repeats a particular placement or phase. Keep it fixed to compare physical controls. |
| `samples` | 32, range 8–512 | Curve sampling resolution. Short straight hachures need only two vertices. |

An optional fourth argument to either constructor sets the path and point budgets. Invalid controls, invalid boxes and exhausted budgets throw `std::invalid_argument`. Zero forcing and zero duration describe a fresh, unmarked patch. Coefficients, material textures and magnifications are drawing choices. Field observations or a sediment-transport model would be needed to predict a real beach.

## Parameter studies

Each link opens a full-size SVG. Start at the outlined baseline. Read across the first grid to vary grain diameter at fixed force, then down to vary force at fixed diameter. The strips underneath vary material, incidence, exposure and seed one at a time. The five slope-sensitive forms also have a rise/run strip. Every cell records its numeric inputs in SVG attributes. [Editable C++ study generator](../../../examples/wave-beach-studies.cc)

| Form and study | What to look for |
| --- | --- |
| [Cusps](wave-beach/cusps.svg) | Neighboring arcs meet at seaward horns. Follow the depth of the embayments across the grid. |
| [Domes](wave-beach/domes.svg) | A closed perimeter and a shorter shoulder describe a raised blister. Compare the size and irregularity of the rims. |
| [Rills](wave-beach/rills.svg) | Tributaries end on a sinuous trunk. Changing slope lengthens the drain while preserving its junctions. |
| [Steps](wave-beach/steps.svg) | Two long edges locate the lip and toe. Short downhill strokes make the width of the scarp legible. |
| [Pinholes](wave-beach/pinholes.svg) | Small, closed apertures vary in radius and spacing. A new seed relocates the vents. |
| [Ripple marks](wave-beach/ripple-marks.svg) | Count the crests across shore, then compare their deflection at the same grain size. |
| [Swash marks](wave-beach/swash-marks.svg) | Incomplete, overlapping uprush limits bow inland. Exposure changes their reach. |
| [Backwash marks](wave-beach/backwash-marks.svg) | Two lee-side arms extend seaward from each obstacle. Compare the angle, length and spread of the wakes. |

From the repository root these commands build the examples, run their checks and write the comparison drawings. The native study book also crosses direction with exposure and records the rendered recipes for each form.

```sh
make wave-check
build/cmake/izzi_wave_beach_plate build/wave-beach.svg
build/cmake/izzi_wave_beach_studies build/wave-beach-sheets
python3 scripts/render-examples.py study --group beach-features --strict --output build/wave-beach-study
```

## Follow a mark

In an `izzi.movement/1` path, set `family` to `wave-beach` and `kind` to the feature ID, for example `ripple-marks`. Numeric `params` accept the controls above, with `material` encoded as 0 for quartz sand, 1 for shell hash and 2 for volcanic sand. Set `samples` and `reverse` on the path itself. The zero-based `stroke` parameter selects a single connected line. `span` sets the side length of the generating square in viewport units and defaults to 240.

The sampler carries the stroke's deviation from its endpoint chord along the segment. A horizontal camera move can therefore bow inland, and equal endpoints can trace a complete dome rim. A blank patch gives a straight endpoint pan. The example follows swash stroke 2 for six seconds. [Movement document](../../../examples/wave-beach.movement.json) · [Camera and layer guide](../movement/movement.md)

```sh
build/cmake/tests/izzi_movement_camera_preview examples/wave-beach.movement.json build/swash-camera
```
