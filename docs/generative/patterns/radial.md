# Family: radial

[Manual](../../../index.md) › [Patterns](index.md)

Headers: `src/izzi-svg-radial.h` (aggregate include),
`src/izzi-svg-radial-base.h` (410 lines), `radial-arc.h` (198),
`radial-direction-arc-glyph.h` (129), `radial-fill-hexagon.h` (167),
`radial-kusama.h` (577), `izzi-svg-radial-fill-triangle.h`, and `izzi-svg-radial-swarm-metadata.h` for typed
alpha60-swarm-metadata adapters.

## API surface

- `izzi::radial::detail` utilities: id/value maps (`id_value_umap`,
  `value_id_ummap`), point hashing (`PointHash`, `PointEqual`), arc and
  direction-arc-glyph types, kusama-style fill composition.
- `izzi::graph::radial_orbit_spec` / `radial_dataset` consumed by the graph
  module (from `graph-guilloche.h` usage).
- `swarm_metadata_kusama_values` and `draw_swarm_metadata_kusama` adapt
  normalized age, country, and reviewed ethnicity counts to Kusama orbits.

## Config

Radial orbit/dataset specs used by graph synthesis; base types for arcs and
glyphs.

## Tests and examples

- Indirect: `tests/graph-guilloche-synthesis.cc`, `tests/graph-model.cc`
  (radial datasets feed graph synthesis), `tests/graph-json.cc`,
  `tests/moire.cc`.
- Examples: `examples/radial-text-3.cc`, `examples/radial-text-4.cc`,
  `examples/arc-labels-3.cc`, and the three
  `examples/visualization-radial-kusama-swarm-*.cc` metadata views.

## Usage

- Radial layouts feed the graph/guilloche synthesis path
  (`scene_radial_layout` in guilloche JSON authoring).

## Triangle fills

`izzi::triangle_fills::project(recipe, placement)` constructs a surface and returns its visible faces in SVG paint order. The direct include is `izzi-svg-radial-fill-triangle.h`. Both `izzi-svg-radial.h` and `izzi-svg.h` also expose it. [Public header](../../html/izzi-svg-radial-fill-triangle_8h.html)

| Recipe | Controls and defaults | Geometry |
| --- | --- | --- |
| `lattice_relief` | `rings = 3` (1–64), `rise = 0.55` and `rim_fraction = 0.4` (both 0–1) | A hexagonal patch of `6 × rings²` equilateral cells. Three triangular facets meet at each cell's lifted centroid. Rise is measured in cell side lengths. Heights interpolate by shell from `rise` to `rise × rim_fraction`. A single shell uses `rise`. |
| `polygon_crown` | `sides = 5` (3–64), `roof_ratio = 0.55` (strictly between 0 and 1), `height = 0.5` (0–1) | A regular polygon roof over a unit-radius rim with twice as many edges. For each roof edge there is one triangular side and one trapezoid. The roof circumradius is `roof_ratio` times the rim apothem. The underside is open. |
| `crossed_sheets` | `tilt = π/5` (0 ≤ tilt < π/2), `phase = π/3` (any finite angle) | Two centered equilateral triangles with unit circumradius. Rotate the second in its plane by `phase`, then hinge the sheets about the x axis by opposite tilts. Both sides take paint. |
| `radial_packing` | Six signed entries in `travel`, initially zero, each strictly between −1 and 1 | Six unit triangular blades with stable IDs 0–5. Each blade translates parallel to its outer edge. Equal travel `s` leaves a central regular hexagon of side `abs(s)`. |

`placement{center, radius, view}` defaults to the SVG origin, unit scale and a face-on view. `radius` is the positive number of SVG units per model unit. All angles are radians. The existing orthographic camera applies yaw then pitch. Projection inverts y for SVG. Inputs outside the documented domains throw `std::invalid_argument`. A placement whose projected coordinates overflow throws `std::overflow_error`.

{% raw %}
```cpp
#include <izzi-svg-radial-fill-triangle.h>

izzi::group_element make_crown()
{
  namespace tf = izzi::triangle_fills;
  const tf::placement at{{120, 120}, 90, {0.25, -0.65}};
  const auto faces = tf::project(tf::polygon_crown{5, 0.55, 0.68}, at);
  const izzi::style ink{{210, 159, 81}, 1, {35, 54, 61}, 1, 0.85};
  return tf::render(faces, ink);
}
```
{% endraw %}

Add this group with `svg_element::add_element`. For per-face paint, `render(faces, painter)` calls `painter(izzi::path_element&, const projected_face&)`. Each face carries a stable source `id`, a `ring`, a camera-space unit `normal`, and vertices containing SVG x, SVG y and camera-space z in model units. Larger z is closer. Lattice shells start at 1 and each three consecutive IDs belong to one cell. Crown ID 0 is the roof in ring 0. The side triangles have odd IDs and the trapezoids have positive even IDs, all in ring 1. Sheet IDs are 0 and 1 in ring 0.

The lattice and crown show outward-facing facets. The sheet renderer puts the far part of sheet 1 behind sheet 0 and its near part in front. The two pieces share ID 1. Their `open_seam` lets SVG close the fill while stroking only the original perimeter. At zero tilt, sheet 1 paints last. A face viewed precisely edge-on has zero painted area and is omitted.

For a continuous color wash, define one SVG gradient with `gradientUnits="userSpaceOnUse"` and call `path.add_fill(gradient_id)` for every facet. For stepped color, choose an ink by `ring`. A crown group also fits inside an SVG pattern tile for borders. The example draws all three applications. [C++ example](../../../examples/triangle-radial-fills.cc) · [Vector study](../../development/sessions/20261205.constructing_with_triangles_v1/triangle-radial-fills.svg) · [Archive sources and derivations](../../development/sessions/20261205.constructing_with_triangles_v1.md#triangle-form-sample-set)

To fill a single equilateral triangle with whole cells, project a `triangular_field`. Its first argument supplies the lattice controls and its second selects a sector from 0 through 5. The default is a five-ring flat lattice in sector 4. Each facet keeps the ID it would have in the full hexagon.

{% raw %}
```cpp
#include <izzi-svg-radial-fill-triangle.h>

izzi::group_element make_triangle_sector()
{
  namespace tf = izzi::triangle_fills;
  const auto faces = tf::project(tf::triangular_field{{5, 0, 1}, 0}, {{20, 155}, 140});
  return tf::render(faces, [](izzi::path_element& path, const tf::projected_face& face) {
    const izzi::color_qi fill = face.ring % 2 ? izzi::color_qi{43, 137, 134}
                                             : izzi::color_qi{214, 154, 72};
    path.add_style({fill, 1, {35, 54, 61}, 1, 0.6});
  });
}
```
{% endraw %}

| Additional call in `izzi::triangle_fills` | Controls and result |
| --- | --- |
| `project(nested_contours{levels, ratio}, at)` | Defaults to five levels and a ratio of 0.5. Supply at least one level and a ratio in (0, 0.5]. The ordered faces carry the nesting depth in both `id` and `ring`. A ratio of 0.5 puts each tip at its parent's edge midpoint. An unrepresentably small model radius raises `std::underflow_error`. |
| `render(circular_aperture{center_spacing, ring_radius}, center, radius, clip_id, rings, frame)` | The disk lies in the SVG plane. Both controls are positive multiples of the disk radius and default to 0.95 and 0.76. The returned group includes its circular clip. Give each instance its own ID using letters, digits, dots, hyphens or underscores. The last two arguments are SVG styles. |
| `spherical_edges(mesh, steps_per_edge, at)` | Returns one open `izzi::vrange` per visible edge in mesh edge order. The model origin is the sphere center. Each arc has `steps_per_edge + 1` points, including its exact visible endpoints. Supply at least one step and finite, nonzero vertex directions. Coincident directions and point-only rim contacts give no stroke. Antipodal directions raise `std::invalid_argument`. |
| `net_strip(mesh, at)` | Unfolds a triangular-faced convex mesh, centers its planar bounds and scales its longer span to twice the placement radius before camera rotation. Paint the returned faces by their original mesh ID or reference one user-space gradient across the hinges. |
| `spherical_edge_paths(mesh, steps_per_edge, at)` | Each visible arc carries the two source vertex IDs in `vertices` and its clipped open polyline in `points`. Sampling, order and coordinates match `spherical_edges`. |
| `polar_cells(polar_grid)` | Returns `band`, `sector`, `half`, analytic model `area` and sampled SVG `outline` for each cell. Use at least three sectors, one band, one curve step and an inner radius in [0, 1). Set `law` to `radial_law::equal_area` or `equal_width`. The two independent flags alternate the half-turn and the diagonal on odd-numbered bands, counting from zero. |

For example, stroke a spherical frame with the existing polyline primitive.

{% raw %}
```cpp
#include <izzi-svg-radial-fill-triangle.h>
#include <izzi-svg-render-basics.h>

izzi::group_element make_spherical_frame()
{
  namespace ph = izzi::polyhedra;
  namespace tf = izzi::triangle_fills;
  const auto mesh = ph::convex_mesh(ph::solid_id::icosahedron);
  const izzi::style pen{izzi::color::none, 0, {35, 54, 61}, 1, 1.4};
  izzi::group_element group;
  group.start_element();
  for (const auto& edge : tf::spherical_edges(mesh, 24, {{100, 100}, 80, {0.38, -0.27}}))
    group.add_element(izzi::make_polyline(edge, pen));
  group.finish_element();
  return group;
}
```
{% endraw %}

From the repository root, build *Constructing with Triangles*, its offline gallery and the three original plates. The book includes the Fuller photographs, all 243 small folds, twelve large-mesh folds, the Archimedean face-scale grids, and 37 cross-family experiments. The ordered gallery inventory and the PDF share the same illustrations and page numbers. Illustrated book · [Study and source inventory](../../development/sessions/20261205.constructing_with_triangles_v2.md)

```sh
make examples-triangles
# Open build/cmake/triangle-examples/index.html locally
# PDF at outputs/constructing-with-triangles-v2.pdf
```

## Assessment

Status: `ASSESSED-FIRST-PASS`.
Open items: radial lacks a family-level public facade beyond the aggregate
include; decide whether `radial.h` should expose named entry points.
