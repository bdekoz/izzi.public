# Generative color families

[Manual](../../../index.md)

[Compare colors, bands and dyads](#colors-color-bands-and-color-dyads) · [Choose a palette](#choose-a-palette) · [Try ten foregrounds on Asama blue](#ten-foregrounds-on-asama-blue)

## Colors, color bands and color dyads

Draw nine rings. Give them all the same blue, vary the blue from ring to
ring, or use the blue for the ground and choose a second color for the
lines. The circles stay in the same places in all three drawings.

![Left to right, nine blue rings on white, nine shades from a blue band, and dark plum rings on a blue ground](../../image/generative_colors.svg)

| From left to right | What you choose | How the drawing uses it |
| --- | --- | --- |
| **Color** | One paint. A named `izzi::color` has an RGB value expressed as `izzi::color_qi`. | Every ring uses `color::asamablue` (`#0189FF`). |
| **Color band** | A starting color and a span of related palette entries. A seed makes the sequence repeatable. | `make_color_band(cband_b, 9, band_model::rgb, 42)` gives each ring its own blue. |
| **Color dyad** | Two colors with distinct roles, background and foreground. | Asama blue becomes the ground. The lines use `#2F0A36`, its saved partner at 4.95:1 contrast. |

A **palette** collects choices. A palette of colors lets you select one
paint at a time. A palette of dyads lets you carry the relationship between
the marks and the ground from one drawing to the next.

[Draw the rings](#draw-the-three-studies) · [Browse the dyads](dyads.html) · [Color API guide](color.md) · [Palette reference](../../html/izzi-svg-color-palette_8h.html)

## Choose a palette

`izzi::spectrum<izzi::palette_kind::izzi>()` selects the Izzi palette. Each tag selects a compile-time table. The counts below include repeated entries and stop before the trailing `color::none` sentinel. The example passes the entire table to the swatch renderer, so its SVG also has a position for the sentinel. Palette definitions · [Swatch example](../../../examples/color-palette-kind.cc)

| Palette | Selection tag | Entries before the sentinel |
| --- | --- | ---: |
| Izzi | `izzi` | 153 |
| Izzi by hue | `izzi_hue` | 132 |
| Traditional colors of Japan | `jp` | 117 |
| ColorBrewer, six 3-step sequential ramps | `colorbrewer2s3s` | 18 |
| ColorBrewer, six 7-step sequential ramps | `colorbrewer2s7s` | 42 |
| ColorBrewer, six 9-step sequential ramps | `colorbrewer2s9s` | 54 |
| CIECAM02 | `ciecam02` | 72 |
| CIECAM16 | `ciecam16` | 60 |
| CIECAM16 with J fixed at 70 | `ciecam16j70` | 88 |
| ESRI bathymetry, small | `esri_s_bathymetry` | 7 |
| ESRI bathymetry, medium | `esri_m_bathymetry` | 11 |

`make docs-release-check` compares each count with `spectrum<K>().size() - 1` and reports the tag and expected count when a table changes. [Release checks](../../building.md#documentation-checks-and-api-generation)

## Bands, tints and swatches

| Task | API or example |
| --- | --- |
| Generate a band from a named hue | `make_color_band` accepts an RGB or HSV model and a seed. The RGB path mixes in linear-light sRGB. The HSV path varies saturation and value. [Band reference](../../html/izzi-svg-color-band_8h.html) · [Four-band example](../../../examples/color-band-expand-to-larger.cc) |
| Reproduce a selection | Pass a seeded engine to `random_color`, keep a `color_cursor` for sequence position, or retain a `color_band_cache` for repeated draws. [Palette accessors](../../html/izzi-svg-color-palette_8h.html) · [Band cache](../../html/izzi-svg-color-band_8h.html) |
| Compare color coordinates or lighten a color | `color_qi` holds RGB channels from 0 to 255. `color_qf` uses hue in degrees and saturation/value from 0 to 1. It provides stepwise and percentage tint methods. [Color reference](../../html/izzi-svg-color_8h.html) · [RGB/HSV comparison](../../../examples/color-rgb-hsv-2.cc) · [Tint study](../../../examples/color-tint-perceptual-1.cc) |

For a paper proof, start with the [P9000 swatches](../../workflow/visual/epson-p9000.md#exact-starter-colors).
Compare the same crop at actual size on Metallic Photo Paper Glossy and
[record the print settings](../../workflow/visual/epson-p9000.md#7-proof-sequence-and-decision-record).
RGB values alone cannot predict cartridge use.

## Color dyads

Use `izzi::make_randoma11y_pair(blue)` to get the saved foreground for a
palette color. Use `izzi::make_randoma11y_pairs(blue, 10)` to try ten
foregrounds on the same ground. Both work offline.

[Lookup example and missing colors](color.md#use-a-color-dyad) · [Dyad API](../../html/izzi-svg-color-dyad_8h.html) · [Background and foreground fields](../../html/structizzi_1_1color__dyad.html)

![Plum rings and type on Asama blue, blue on plum, and plum on blue at half opacity over white](../../image/color-dyads.svg)

The [C++ example](../../../examples/color-dyads.cc) paints the same rings and
type three times. The first two panels exchange the roles of the two
colors. Both measure **4.95:1**. On the right, only the blue ground has
50% opacity. Over white it becomes `#80C4FF`, so the opaque plum marks
measure **9.25:1** against the visible ground.

### Ten foregrounds on Asama blue

The [standalone C++ example](../../../examples/color-dyads-ten.cc) sets
`n = 10` and calls `make_randoma11y_pairs(color::asamablue, n)`.
It draws two rows of five swatches on Asama blue (`#0189FF`).

![Ten dark inks on Asama blue, beginning with the saved plum. Each disc carries blue type and its hex code appears below in the ink color.](../../image/color-dyads-ten.svg)

Read left to right across each row. The first ink is the same plum
as in the ring study. The next nine come from a search of 24-bit RGB
colors at 4.5:1 contrast or higher. Every disc and its hex label use the
same ink. The letters inside each disc use the original blue.

To render just this example, run these commands from the source checkout.

```sh
mkdir -p build/asama-blue
c++ -std=c++20 -Isrc examples/color-dyads-ten.cc -o build/asama-blue/color-dyads-ten
(cd build/asama-blue && ./color-dyads-ten)
```

Open `build/asama-blue/color-dyads-ten.svg`. The [API guide](color.md#choose-several-foregrounds)
shows how to print the RGB values and skip trailing `color::none` entries.

### Which backgrounds have a partner?

Each of the 549 distinct RGB colors in the eleven palettes has a saved
foreground. Repeated slots share the same dyad. For example, Izzi slot
100 and Izzi by hue slot 79 both select Asama blue, counting from zero.
Five more named colors sit outside the tables. They are `gray02`,
`duboisblue4`, `command`, `science` and `engineering`.

The collection has **554 dyads**. Three come from earlier project selections.
We generated the other 551 with [RandomA11y](https://randoma11y.com/)
by John Otander and Adam Morse, keeping each background fixed.

[Browse by palette, name or hex value](dyads.html) · [Download the pairs and palette order](randoma11y-dyads.json) · [How the pairs were chosen](../../development/sessions/20261213.color-randoma11y-api-palette.md#the-izzi-dyad-palette)

Every saved pair reaches [4.5:1 contrast](https://www.w3.org/WAI/WCAG22/Understanding/contrast-minimum.html)
for opaque sRGB colors. Swapping the two roles preserves that ratio and
changes which color occupies most of the drawing. If a layer is transparent,
check the resulting colors where the marks meet the ground. For print,
compare a [physical proof](../../workflow/visual/epson-p9000.md#7-proof-sequence-and-decision-record).

## Draw the three studies

Save this as `generative_colors.cc`. The right panel uses
`make_randoma11y_pair(blue)` to look up the foreground. Try exchanging
`blue` and `ink` in that panel.

```cpp
#include <izzi-svg.h>

int main()
{
  using namespace izzi;
  svg_element page("generative_colors", {720, 220});
  const color_qi blue = color::asamablue;
  const auto band = make_color_band(cband_b, 9, band_model::rgb, 42);
  const color_qi ink = make_randoma11y_pair(blue);

  for (int panel = 0; panel < 3; ++panel) {
    const double x = 240 * panel;
    const color_qi ground = panel == 2 ? blue : color::white;
    page.add_element(make_rect({x, 0}, {ground, 1, ground, 0, 0}, {240, 220}));
    for (int i = 0; i < 9; ++i) {
      const auto stroke = panel == 0 ? blue : panel == 1 ? band[i] : ink;
      const style line{ground, 0, stroke, 1, 5};
      page.add_element(make_circle({x + 120, 110.0 + 3 * i}, line, 88 - 9 * i));
    }
  }
}
```

From the repository root, run

```sh
c++ -std=c++20 -Isrc generative_colors.cc -o generative_colors
./generative_colors
```

Open `generative_colors.svg`. Change only the seed from 42 to 43 and
redraw. Only the center panel changes.

## Examples and checks

Run `make color-check` for the palette examples, functional checks and
vocabulary check. Run `make color-review` to generate palette, dyad, band,
tint and conversion SVGs under `outputs/review/feedback/visual/color/round-01/`.
Open `dyads/color-dyads.svg` for the three panels and
`dyads-ten/color-dyads-ten.svg` for the ten foregrounds.

Rendered RGB/HSV comparison · Review generator

The [August assessment](assessment_plan.md) records the original API and
testing priorities. The [August gallery](https://situationshipin.space/review/palette-20260822-index/)
shows an earlier rendering.
