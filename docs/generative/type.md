# Type

[Manual](../../index.md)

An anchor relates a run of text to a point in the drawing. For a horizontal
word read from left to right, `start` puts the beginning at the point,
`middle` centers the advance there and `end` puts the end there. The
letter shapes can extend beyond those positions.

| Task | Input and result | Example |
| --- | --- | --- |
| Align a label | Set the anchor in `izzi::typography`. `izzi::sized_text` places a live SVG text run at the given coordinates. | [Three anchors](../../examples/text-1.cc) |
| Turn a label | `izzi::sized_text_r` adds a rotation in degrees around the placement point. | [Rotated text](../../examples/rotated-text-1.cc) · [Drawing helpers](../html/izzi-svg-render-basics_8h.html) |
| Design a sign | Choose the mounting and light direction, then use the resulting OpenType font. | [AtkinsonNextEL shadow type](../workflow/visual/tool_shadow_type.md#compare-the-noon-shadows) |

## Put three words on one guide

Save this as `type.cc`. The three horizontal words share one x coordinate.
The last word rotates around its middle anchor on the right.

![The start, middle and end of asama touch a red guide, with a rotated word at right](../image/type.png)

```cpp
#include <izzi-svg.h>

int main()
{
  using namespace izzi;
  svg_element page("type", {360, 180});
  const style guide{color::white, 0, color::red, 1, 1};
  page.add_element(make_line({130, 10}, {130, 170}, guide));
  auto face = k::ssans_typo;
  face._M_anchor = typography::anchor::start;
  sized_text(page, face, 22, "asama", 130, 40);
  face._M_anchor = typography::anchor::middle;
  sized_text(page, face, 22, "asama", 130, 95);
  sized_text_r(page, face, 22, "asama", 290, 90, 90);
  face._M_anchor = typography::anchor::end;
  sized_text(page, face, 22, "asama", 130, 150);
}
```

From the root of the source checkout, run

```sh
c++ -std=c++20 -Isrc type.cc -o type-example
./type-example
```

Open `type.svg` and compare the words against the red line. Change the last
argument of `sized_text_r` to `-90`. The reading direction reverses around
the same point. Font availability affects the width of live text.

For signage the orientation also changes where light reaches a recessed
letter. Compare the **Outside**, **Incised** and **Incised-CCW90** versions
of the same capital at noon, then change the hour.
[Five solar hours and the mounting instructions](../workflow/visual/tool_shadow_type.md)
