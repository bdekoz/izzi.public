# Wave patterns

[Manual](../../../index.md) › [Patterns](index.md)

Use **Hamonshū** for a picture of the water itself. Use **Beach Features** for a picture of what water leaves in the sediment. Both produce SVG-ready polylines that a caller can style, clip, project or follow with a camera.

| Subgroup | Choose it to draw | C++ entry point |
| --- | --- | --- |
| [Hamonshū](wave-hamonshu.md) | Currents, breakers, eddies and other graphic water motifs. The guide connects the three-volume source catalogue to the 153 volume-2 specimens and their procedural interpretations. | `izzi::wave::hamonshu::make_motif_geometry` |
| [Beach Features](wave-beach-features.md) | Cusps, domes, rills, steps, pinholes, ripple marks, swash marks and backwash marks. Compare sediment, wave direction, exposure and forcing for each form. | `izzi::wave::beach::make_geometry` |

```cpp
#include <izzi-wave.h>

namespace water = izzi::wave::hamonshu;
namespace beach = izzi::wave::beach;

const water::pattern_box panel{0, 0, 320, 180};
auto current = water::make_motif_geometry(water::pattern_specs.front(), panel);
auto sand = beach::make_geometry(beach::feature::ripple_marks, panel);
```

Both results expose `paths`, `bounds` and `point_count`. Each path carries its ordered vertices and a closure flag. The original Hamonshū header and catalogue IDs remain available through `izzi::hamonshu`. [Wave header](../../html/izzi-wave_8h.html) · [Hamonshū source gallery](hamonshu-water-gallery.html) · [Eight beach parameter studies](wave-beach-features.md#parameter-studies)

The examples renderer accepts `--group hamonshu` and `--group beach-features` to select either subgroup. The broader `--group wave` also includes the existing engraved wave constructions in the review book. [Native form and composition workflows](../../examples/workflows.md)
