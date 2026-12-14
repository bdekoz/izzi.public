# Palette selection, color bands, tints and dyads

[Manual](../../../index.md) › [Color](index.md)

Choose a named palette for a stable sequence of colors across figures. Choose a seeded band to vary related hues within one composition. The color-family overview lists every table and gives its size before the trailing sentinel. [Palette list and counts](index.md#choose-a-palette)

## Select and display a palette

`izzi::spectrum<izzi::palette_kind::jp>()`, for example, returns the Japanese palette by const reference. Each of the eleven tags selects a compile-time table. The compatibility function `active_spectrum()` returns a mutable working copy initially populated from `izzi_hue_palette`. Use an explicit table when the drawing depends on a particular order. [Palette accessors](../../html/izzi-svg-color-palette_8h.html) · Palette data

`display_color_qis` draws a labeled swatch for each supplied entry. The palette example uses the default Atkinson Hyperlegible typography. For a sequence of draws, a `color_cursor` keeps the position between calls. For a random sequence, pass the same `std::mt19937_64` engine by reference to successive calls to `random_color`. The convenience overload constructs a fresh engine with the default seed on each call. [Eleven swatch grids](../../../examples/color-palette-kind.cc) · [Swatch renderer](../../html/izzi-svg-render-basics_8h.html)

## Generate a band or tint

| Operation | Behavior |
| --- | --- |
| RGB band | `izzi::make_color_band(izzi::cband_b, 24, izzi::band_model::rgb, 42)` generates 24 blues by mixing pairs from the band in linear-light sRGB. The seed reproduces the sequence for the same input palette. |
| HSV band | `band_model::hsv` walks the hue band, varies saturation and value, and collects distinct colors. The requested iteration count can differ from the number of colors returned. |
| Cached band | Construct a `color_band_cache` with the size, model and seed. Its `next` method consumes precomputed entries. The test constructs a 400-entry cache and draws from the red band. Band test |
| Tint | `color_qf::tint_perceptual` takes a step from 0 through 10. `tint_percentage` takes the percentage of original saturation to retain and also adjusts brightness. Both return RGB. |

A `colorband` names a starting color and a run of palette entries. The header defines ten such constants. The default engine seed is `0x697A7A69`. `color_qi` stores integer RGB channels from 0 to 255. `color_qf` expresses HSV with hue in degrees and saturation and value from 0 to 1. [Band implementation](../../html/izzi-svg-color-band_8h.html) · [RGB, HSV and tint methods](../../html/izzi-svg-color_8h.html) · [Tint example](../../../examples/color-tint-perceptual-1.cc)

## Use a color dyad

An [`izzi::color_dyad`](../../html/structizzi_1_1color__dyad.html) holds two
`color_qi` values in drawing order. Paint the `background` first, then use
the `foreground` for marks or type. You can choose both colors yourself
or look up a pair in the [RandomA11y palette](dyads.html).

```cpp
#include <izzi-svg-color-dyad.h>

int main()
{
  constexpr izzi::color_qi blue = izzi::color::asamablue;
  constexpr auto ink = izzi::make_randoma11y_pair(blue);
  static_assert(ink == izzi::color_qi{47, 10, 54});

  constexpr izzi::color_dyad original{blue, ink};
  constexpr izzi::color_dyad reversed{original.foreground, original.background};
  static_assert(reversed.foreground == blue);

  const izzi::color_qi input{51, 102, 153};  // #336699 has no saved match.
  const auto chosen = izzi::find_randoma11y_dyad(input).value_or(original);
  return chosen.background == blue ? 0 : 1;
}
```

`make_randoma11y_pair` returns the foreground and throws `std::out_of_range`
on a miss. `find_randoma11y_dyad` returns the whole pair or `std::nullopt`.
The example falls back to the complete blue and plum pair so its foreground
stays on the background it was checked against.

Lookup uses the exact background RGB. Several backgrounds can share one
foreground, so reverse a pair by exchanging its fields. Channels above
255 and the reserved RGB encodings of `color::none` (`#010000`) and
`color::last` (`#000001`) have no match.

Iterate over `izzi::randoma11y_dyads` for all 554 pairs in ascending
background RGB order. An `izzi::dyad_palette<N>` has exactly `N` usable
entries and no sentinel. The saved pairs meet 4.5:1 for opaque sRGB.
Custom dyads can have any contrast. Check the visible colors again when
using transparency.

[C++ reference](../../html/izzi-svg-color-dyad_8h.html) · [Original, reversed and translucent examples](index.md#color-dyads) · [Ring study](index.md#draw-the-three-studies) · [Saved pairs and palette positions](randoma11y-dyads.json)

## Choose several foregrounds

Use `make_randoma11y_pairs(background, n)` to get an `izzi::color_qis`
vector of exactly `n` foregrounds. For a saved background the first
entry equals `make_randoma11y_pair(background)`. For any other valid
background, including `#336699`, the search supplies every entry.

```cpp
#include <izzi-svg-color-dyad.h>
#include <iostream>

int main()
{
  using namespace izzi;
  const auto inks = make_randoma11y_pairs(color::asamablue, 10);
  for (const auto ink : inks) {
    if (ink == color::none)
      break;
    std::cout << to_string(ink) << '\n';
  }
}
```

The search visits 24-bit RGB colors in a repeatable order and stops as
soon as it has enough distinct matches. Asking for twenty keeps the first
ten unchanged. Each usable ink reaches at least 4.5:1 on the opaque
background. Only the first ink of a saved pair comes from the table.
Izzi computes the alternatives locally.

If the search runs out of matches, every remaining slot is `color::none`.
For example, Asama blue has 224,022 usable matches. A request for 224,025
ends in three `color::none` entries. A count of zero returns an empty
vector. An invalid channel or a reserved background fills every slot
with `color::none`.

[See the first ten inks](index.md#ten-foregrounds-on-asama-blue) · [Asama blue SVG example](../../../examples/color-dyads-ten.cc) · [How the search works](../../development/sessions/20261213.color-randoma11y-api-palette.md#searching-the-full-rgb-range)

## Examples and checks

Run `make color-check` for the CTest examples, functional tests and vocabulary check. Run `make color-review` to regenerate the eleven palette SVGs plus the dyad, band, tint and conversion studies. The four-band example draws 100 blues, oranges, purples and reds per band. [Dyad example](../../../examples/color-dyads.cc) · [Band example](../../../examples/color-band-expand-to-larger.cc) · [RGB/HSV study](../../../examples/color-rgb-hsv-2.cc) · Review generator
