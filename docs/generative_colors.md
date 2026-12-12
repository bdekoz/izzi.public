# Generative color families

Izzi supplies named palettes for SVG artwork, seeded color bands for variations within a hue, and RGB/HSV conversions and tints. Choose a palette when order matters across several figures. Use a band when a composition needs related variations. [Color API guide](generative_colors/color.md) · [Palette reference](html/izzi-svg-color-palette_8h.html)

## Choose a palette

`svg::spectrum<svg::palette_kind::izzi>()` selects the Izzi palette. Each tag selects a compile-time table. The counts below include repeated entries and stop before the trailing `color::none` sentinel. The example passes the entire table to the swatch renderer, so its SVG also has a position for the sentinel. Palette definitions · [Swatch example](../examples/color-palette-kind.cc)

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

`make docs-release-check` compares each count with `spectrum<K>().size() - 1` and reports the tag and expected count when a table changes. [Release checks](building.md#documentation-checks-and-api-generation)

## Bands, tints and swatches

| Task | API or example |
| --- | --- |
| Generate a band from a named hue | `make_color_band` accepts an RGB or HSV model and a seed. The RGB path mixes in linear-light sRGB. The HSV path varies saturation and value. [Band reference](html/izzi-svg-color-band_8h.html) · [Four-band example](../examples/color-band-expand-to-larger.cc) |
| Reproduce a selection | Pass a seeded engine to `random_color`, keep a `color_cursor` for sequence position, or retain a `color_band_cache` for repeated draws. [Palette accessors](html/izzi-svg-color-palette_8h.html) · [Band cache](html/izzi-svg-color-band_8h.html) |
| Compare color coordinates or lighten a color | `color_qi` holds RGB channels from 0 to 255. `color_qf` uses hue in degrees and saturation/value from 0 to 1. It provides stepwise and percentage tint methods. [Color reference](html/izzi-svg-color_8h.html) · [RGB/HSV comparison](../examples/color-rgb-hsv-2.cc) · [Tint study](../examples/color-tint-perceptual-1.cc) |

## Examples and checks

Run `make color-check` for the palette examples, functional checks and vocabulary check. Run `make color-review` for SVGs grouped by palette, band, tint and conversion under `outputs/review/feedback/visual/color/round-01/`. The August gallery records an earlier rendering. Rendered RGB/HSV comparison · Review generator · [August gallery](https://situationshipin.space/review/palette-20260822-index/)
