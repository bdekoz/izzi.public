# Forms

A point can locate a mark, a vertex or the center of a whole figure. Start
with the geometry you need. Add a drawing style when you are ready to place
it on a page. The C++20 [geometry header](html/izzi-geometry_8h.html)
brings the following operations together.

| Task | Input and result | Example |
| --- | --- | --- |
| Locate a mark | A pair of coordinates in `svg::point_2t` gives the center of a circle or an endpoint of a line. | [Point types](html/izzi-points_8h.html) |
| Trace a curve | A rolling circle produces sampled points or SVG path data. An oscillator can write path data directly. | [Roulette](generative_patterns/roulette.md) · [Harmonograph](generative_patterns/harmonograph.md) |
| Close a boundary | `svg::make_polygon` joins an ordered range of vertices and closes the last edge. | [Polygon builders](html/izzi-polygons_8h.html) · [Triangle fills](generative_patterns/radial.md#triangle-fills) |
| Draw a solid | A catalog ID or a mesh supplies the vertices and faces. Select a camera for a view or unfold the faces for a net. | [Polyhedral geometry](development/20261129.non_platonic_geometry.md#header-names-and-call-sites) · [Interactive atlas](../outputs/polyhedral-atlas/index.html) · [Print PDF](../outputs/polyhedral-atlas/polyhedral-atlas.pdf) |

## From three points to a solid

Save the following as `generative_forms.cc`. The first two groups use the
same three points, shifted 140 units across the page. The last group shows
a tetrahedron, a solid with four triangular faces. It has its own 3D vertices.

![Three points, their triangular outline and a projected tetrahedron](image/generative_forms.png)

{% raw %}
```cpp
#include <izzi-geometry.h>

int main()
{
  using namespace svg;
  svg_element page("generative_forms", {420, 140});
  const style ink{color::white, 0, color::black, 1, 2};
  vrange triangle{{70, 20}, {20, 115}, {120, 115}};
  for (auto& p : triangle) {
    page.add_element(make_circle(p, ink, 4));
    std::get<0>(p) += 140;
  }
  page.add_element(make_polygon(triangle, ink));
  page.add_element(make_polyhedron({350, 70}, ink, 60,
      izzi::polyhedra::solid_id::tetrahedron, "Tetrahedron", {0.45, 0.25}));
}
```
{% endraw %}

From the root of the source checkout, run

```sh
c++ -std=c++20 -Isrc generative_forms.cc -o generative_forms
./generative_forms
```

Open `generative_forms.svg`. Change only the camera angles `{0.45, 0.25}`,
in radians. The projected edges move while the three points and the flat
triangle stay fixed. To arrange copies of any one drawing, see
[Repeating a form](composition.md#repeating-a-form).
