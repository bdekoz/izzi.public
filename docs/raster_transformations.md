# Raster transformations

A photograph can supply the pixels visible on a page, or it can guide a
new drawing. Choose which information the SVG should keep.

| Task | Input | What the SVG contains |
| --- | --- | --- |
| Place an image | Give `svg::image_element` a source, position, width and height. Keep a relative image file with its SVG. | An image reference. [Placement example](../examples/image-1.cc) · [SVG elements](html/izzi-svg-elements_8h.html) |
| Turn tone into marks | Give `izzi::portrait::prepare` linear luminance, a subject mask and a crop. Resolve the drawing at a physical width. | Dots and engraved strokes. [Portrait engraving](portrait.md) · [Core API](html/izzi-portrait_8h.html) |
| Place the engraving within a larger drawing | Pass the resolved marks and paint to `render_fragment`. Set the drawing units per millimeter to match the page. | A vector group that can share the page with type and ornament. [SVG adapter](html/izzi-svg-portrait_8h.html) · [Anniversary 24](composition.md#anniversary-24) |

## Draw five tones

This example supplies a small raster in memory. The source has five
bands of linear luminance. A mask filled with ones includes the entire
rectangle. A photograph would need a decoder to supply the same two
planes. Save the program as `raster_transformations.cc`.

![Five bands progress from sparse marks at left to close crosshatching at right](image/raster_transformations.png)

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
For a change of ink alone, reuse the resolved drawing with another paint
specification.
[Preparation, resolution and paint](portrait.md#boundaries)
