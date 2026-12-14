# Further experiments in composition

[Manual](../../index.md) › [Composition](index.md)

Start with the [eight-lobed contour](../generative/patterns/guilloche-enrichment/json/contour-regular-sparse.json).
Make a row, turn it into a ring, then borrow the idea of the offset pair
from [Anniversary 24](index.md#anniversary-24). These small studies
use the public examples. They need no photographs or production masters.

## Place one form and repeat it

Run the following two blocks from the root of the Izzi source checkout.
The first builds the [native renderer](../generative/patterns/guilloche-expanded-field.md#render-a-sheet-or-a-single-example).
The second uses Python 3 to write editable `izzi.guilloche-scene/1` JSON,
resolved parameters and SVGs under `build/composition-study`.

```sh
cmake -S . -B build/composition-study
cmake --build build/composition-study --target izzi_guilloche_expanded_field
```

`origin` is an `[x, y]` pair in drawing units from the top left. On this
320 × 320 field, x increases to the right and y increases down the page.
The contour's `rotation` is in radians. The helper scales both `radius`
and `ring_spacing`, keeping the pen width fixed.

```sh
python3 - <<'PY'
import json
import math
from pathlib import Path
from random import Random
from subprocess import run

out = Path("build/composition-study")
library = Path("docs/generative/patterns/guilloche-enrichment/json")
base = json.loads((library / "contour-regular-sparse.json").read_text())
flower = base["layout"]["geometries"][0]
rings = json.loads((library / "flinque-eccentric-bare.json").read_text())
disk = rings["layout"]["geometries"][0]

def draw(name, forms):
    scene = dict(base, scene_id=name, content=dict(kind="none", accessible_label=name))
    items = [dict(form, id=f"unit-{i}") for i, form in enumerate(forms)]
    scene["layout"] = dict(base["layout"], geometries=items)
    source = out / f"{name}.json"
    source.write_text(json.dumps(scene, indent=2))
    run([out / "izzi_guilloche_expanded_field", source,
         out / f"{name}.svg", out / f"{name}.resolved.json"], check=True)

def motif(x, y, s, turn=0):
    return dict(flower, origin=[x, y], radius=flower["radius"]*s,
                ring_spacing=flower["ring_spacing"]*s, rotation=turn)

draw("one", [motif(160, 160, 0.75)])
draw("shift", [motif(105, 160, 0.75)])
draw("pair", [motif(90, 160, 0.5), motif(230, 160, 0.5)])
angles = [math.tau*i/6 for i in range(6)]
draw("ring", [motif(160+96*math.cos(a), 160-96*math.sin(a), 0.32, a)
              for a in angles])

centers = [(x, y) for y in (90, 230) for x in (55, 160, 265)]
draw("grid", [motif(x, y, 0.34) for x, y in centers])
rng = Random(24)
draw("jitter", [motif(x, y+rng.randint(-18, 18), 0.34) for x, y in centers])

def unit(x, y, dx):
    return [motif(x, y, 0.34),
            dict(disk, origin=[x+dx, y+12], radius=24, aperture_radius=23, rings=12)]

draw("offset", [g for x, y in centers for g in unit(x, y, 16)])
draw("alternate", [g for x, y in centers for g in unit(x, y, -16 if x == 160 else 16)])
PY
```

Each entry in `layout.geometries` places one form. The source scene has
`include_radial_field` set to `false`. The six positions in `ring` come
from the six angles above. Changing the layout's `symmetry_order` alone
would leave these positions unchanged.

## Change one relationship

Open the SVGs at the same size. Read the gaps first and then the ink.

| Comparison | Next edit to try in the Python block | Question |
| --- | --- | --- |
| `one` and `shift` | Change `motif(105, 160, 0.75)` to `motif(105, 160, 1.0)`. | At what scale does the left edge cut the contour? |
| `pair` | Replace the second call with `motif(230, 160, 0.3)`. | Does the smaller, more tightly ruled band still balance the larger one? |
| `ring` | Replace `0.32, a` with `0.32, 0`. Then try `angles[:-1]` in the loop. | What changes when only the centers turn? Where does the eye go when one position is empty? |
| `grid` and `jitter` | Keep `Random(24)` and change `randint(-18, 18)` to `randint(-4, 4)`. | How much freedom can each row tolerate before it loses its direction? |
| `offset` and `alternate` | Try `unit(x, y, 0)` or change `y+12` to `y`. | Which change aligns the two centers? Which changes the interval between neighboring pairs? |

To test **notan**, add `flower = dict(flower, rings=16, ring_spacing=2.5)`
before defining `motif`. Compare the resulting `offset.svg`
to a saved copy at thumbnail size. Does the band still separate from the
smaller disk? The [illustrations in the chapter](index.md#repeating-a-form)
use the original settings. For example, to make a preview with Inkscape, run
`inkscape build/composition-study/ring.svg --export-width=384 --export-filename=build/composition-study/ring.png`.

## Cut a reserve through one or two inks

Render the [two-ink example](../../examples/generative/guilloche-expanded-field/paper-reserve.json)
and a copy with one paint instruction removed. This block also needs `jq`.

```sh
out=build/composition-study
src=examples/generative/guilloche-expanded-field/paper-reserve.json
jq '.palette.paint |= map(select(.plate_index == 1))' "$src" > "$out/one-ink.json"
"$out/izzi_guilloche_expanded_field" "$src" "$out/both.svg" "$out/both.resolved.json"
"$out/izzi_guilloche_expanded_field" "$out/one-ink.json" "$out/one-ink.svg" "$out/one-ink.resolved.json"
```

In `both.svg` plate 2 cuts through both sets of lines. In `one-ink.svg`
plate 2 cuts only the teal ink, so the navy lines remain in the circle.
Place each on a colored ground to see the difference.

## Carry the arrangement to another family

The [composition book](../examples/workflows.md#what-each-workflow-checks)
uses a separate format. In `examples.data/review/compositions.json` the
guilloche, contour, harmonograph and roulette families share these
`hierarchy` placements on a 640 × 360 field.

```json
{
  "placements": [
    [256, 168, 0.98, -6, 0],
    [440, 152, 0.62, 12, 3.14],
    [377, 287, 0.35, -15, 1.2],
    [118, 255, 0.24, 14, 2.4]
  ]
}
```

Each row gives the initial center x and y, uniform scale, rotation in
**degrees** and motion phase in **radians**. This is a fragment of a review
recipe. To compare two existing uses of it in a full source checkout, run

```sh
python3 scripts/render-examples.py composition \
  --composition guilloche-wild-hierarchy --composition contour-wild-hierarchy \
  --output build/composition-book-comparison --strict --png
```

The large form, smaller companion and two satellites keep the same starting
positions. Look for a family in which the finest satellite disappears or two
forms merge. Make the smallest adjustment to spacing or scale that restores
their separate roles. Record the change alongside the original placement.
