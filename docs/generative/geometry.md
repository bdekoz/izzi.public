# Geometry in Izzi, from Platonic solids to crossing faces

[Manual](../../index.md)

November 29, 2026, updated December 11. All seven stages are complete. Use **`izzi-geometry.h`** when a C++ drawing combines points, curves, polygons, and polyhedra. Use **`izzi-polyhedra.h`** when a program needs vertices, face rings, edges, duals, or nets. The native catalog has 123 convex solids. Four regular star polyhedra and a parameterized star prism have a separate surface type. The atlas pairs a 2D net or face diagram with a 3D view computed from the same vertices. [Print atlas, 41 pages](../../outputs/polyhedral-atlas/polyhedral-atlas.pdf) · [Interactive atlas](../../outputs/polyhedral-atlas/index.html) · [Editable SVG example](../../outputs/polyhedral-atlas/polyhedral-atlas.svg)

## What render-basics supported

I audited the headers, compiled the two original examples, and ran the Fuller tests against Izzi revision `8e3242da99e3` before extending them. There were two public ways to draw a solid. The render-basics functions produced styled groups at a point on an existing drawing. The opt-in Fuller mesh functions produced standalone SVG views and face nets. Their coverage differed. V, E, and F below count the vertices, undirected edges, and polygonal faces of the actual mesh.

| Solid | V / E / F | Original render-basics or graph marker | Original mesh, view and net | Current native ID |
| --- | --- | --- | --- | --- |
| Tetrahedron | 4 / 6 / 4 | — | Yes | `tetrahedron` |
| Cube | 8 / 12 / 6 | — | Yes | `cube` |
| Octahedron | 6 / 12 / 8 | `make_octahedron` | Yes | `octahedron` |
| Dodecahedron | 20 / 30 / 12 | — | Unknown name | `dodecahedron` |
| Icosahedron | 12 / 30 / 20 | `make_icosahedron` | Yes | `icosahedron` |
| Cuboctahedron (Archimedean) | 12 / 24 / 14 | — | Yes | `cuboctahedron` |

To inspect the two implementations at the audited revision, run these commands in an Izzi checkout.

```sh
git show 8e3242da99e3:src/izzi-svg-render-basics.h
git show 8e3242da99e3:src/izzi-svg-polyhedral.h
```

The original octahedron draws twelve lines with a fixed projection, accepts fractional coordinates, and checks the radius. The icosahedron uses thirty hand-listed edges, its own fixed projection, integer screen coordinates, and takes the radius directly into that conversion. Both derive their SVG group ID from the radius. Identical-radius instances can repeat an ID. The two three-size examples produced 36 and 90 lines respectively. The checked-in octahedron generation baseline contains three groups and zero lines. Use the live example and the Fuller contract for the octahedron reference. The new group helper supports fractional placement, finite nonnegative radii, and multiple anonymous groups on one page. [Octahedron example](../../examples/octahedron.cc) · [Icosahedron example](../../examples/icosahedron.cc) · Historical octahedron baseline · [Marker dispatch](../html/izzi-svg-graphs-line_8h.html)

The original mesh factory projected each input vertex onto the unit sphere. It then tried vertex triples as supporting planes, scanning every vertex for each triple. That costs up to order V⁴ and assumes all input vertices belong on one sphere. The eight degree-three vertices of a rhombic dodecahedron lie at a different radius from its six degree-four vertices. Normalizing each independently deforms its rhombi. The Fuller view also fixes a 360-unit SVG viewport, numbers front-facing polygons, and dashes hidden edges. Its net binds values by face index and ignores surplus values, a behavior used when a study has more indicators than faces. [Rhombic dodecahedron measurements](https://dmccooey.com/polyhedra/RhombicDodecahedron.html) · [Fuller study bindings](../../examples/fuller-studies.cc) · Fuller regression tests

## Header names and call sites

For user-defined geometry, start with [opaque views of directed loops](#opaque-views-of-directed-loops) or [supplying a fold tree](#supplying-a-fold-tree). The [last two atlas plates](../../outputs/polyhedral-atlas/polyhedral-atlas.pdf#page=40) show both examples.

The four subject headers appear directly in `izzi-geometry.h`. The umbrella also includes the SVG polyhedral adapter so a drawing can use a catalog ID immediately. The curve header collects the existing damped harmonograph, Grignani ribbon, Hamonshū, and roulette headers. The polygon header defines the existing polygon and polygon-marker element builders. Render-basics still exposes them along with its regular path-polygon helper. [Geometry umbrella](../html/izzi-geometry_8h.html) · [Points](../html/izzi-points_8h.html) · [Curves](../html/izzi-curves_8h.html) · [Polygons](../html/izzi-polygons_8h.html)

| Include | Use it for |
| --- | --- |
| `izzi-geometry.h` | One include for composing the geometry families and placing them on an SVG drawing. |
| `izzi-points.h` | 2D and 3D point types, point ranges, distances, and coordinate helpers. |
| `izzi-curves.h` | Sample a roulette with `izzi::sample_roulette`, or draw one of the four curve families. |
| `izzi-polygons.h` | Create a styled `polygon_element` from a point range with `izzi::make_polygon` or `izzi::make_polygon_marker`. |
| `izzi-polyhedra.h` | Standard-library-only C++20 geometry in `izzi::polyhedra`. Enumerate solid types, construct a mesh, compute a polar or a net, or inspect an ordered star face. Includes the circuit API. |
| `izzi-polyhedral-circuits.h` | Construct checked planar loops and compute frontmost fills and visible edge intervals with the standard library alone. |
| `izzi-polyhedral-mesh.h` | Lightweight vertex, mesh, and camera types used by render-basics. Including render-basics alone keeps the coordinate catalog out of that translation unit. |
| `izzi-svg-polyhedral.h` | SVG group adapters, `izzi::polyhedral::view` and `izzi::polyhedral::net`. The adapter also exposes the mesh types from `izzi::polyhedra`. |

A renderer can use the established `origin, style, radius` order and the usual `add_element` composition. The typed overload accepts a catalog ID. The mesh overload lets a caller construct a solid once and draw it at several sizes or camera angles. Radius is a uniform display scale in SVG units. A catalog model's farthest vertex is one unit from its origin. Camera yaw and pitch are in radians. The group renderer offers all edges, visible edges, or dashed hidden edges for convex models. [Drawing helpers](../html/izzi-svg-render-basics_8h.html) · [Catalog and SVG overloads](../html/izzi-svg-polyhedral_8h.html)

```cpp
#include <izzi-geometry.h>

int main()
{
  namespace p = izzi::polyhedra;
  izzi::svg_element page("solids", {510, 340});
  const izzi::style ink{izzi::color::white, 0, izzi::color::black, 1, 1.5};
  page.add_element(izzi::make_polyhedron({90, 90}, ink, 65,
      p::solid_id::truncated_icosahedron, "Truncated icosahedron"));
  page.add_element(izzi::make_polyhedron({250, 90}, ink, 65,
      p::solid_id::rhombic_dodecahedron, "Rhombic dodecahedron",
      {0.4, 0.35}, p::edge_mode::dashed_hidden));
  const auto j92 = p::johnson_mesh(92);
  page.add_element(izzi::make_polyhedron({410, 90}, ink, 65, j92, "J92"));

  const auto star = p::star_prism(7, 3, 1.0);
  page.add_element(izzi::make_star_face({90, 250}, ink, 60, star, 0,
                                       p::face_fill::evenodd));
  page.add_element(izzi::make_polyhedron({250, 250}, ink, 65, star, "{7/3} prism"));
}
```

Running the program writes `solids.svg` in the current directory when the page goes out of scope. The [documentation release check](../building.md#documentation-checks-and-api-generation) compiles and runs this listing using the installed CMake package.

For a non-graphics consumer, `p::catalog()` returns IDs, family, canonical name, Johnson number, and any named dual. `p::convex_mesh("J37")`, `p::johnson_mesh(37)`, and `p::convex_mesh(p::solid_id::j37)` address the same entry. `p::make_mesh(vertices, faces)` builds a convex mesh from outward cyclic rings, derives its edges, and keeps the input coordinates. `p::validate_mesh(m)` checks planarity, strict convexity, incidence, winding, and Euler's relation. `p::unfold_with_hinges(m)` returns planar faces plus parent, child, and the shared edge for each fold. Its simpler `unfold(m)` adapter returns the face coordinates alone. The net has the same linear units as the supplied vertices. [Generated mesh API](../html/namespaceizzi_1_1polyhedra.html) · [Native header](../html/izzi-polyhedra_8h.html) · [Compilable atlas example](../../examples/polyhedral-atlas.cc)

## A finite catalog with one drawing path

The five earlier mesh entries retain their vertex indices, cyclic face order, and face numbers. The catalog now reads indexed rings and derives unique edges directly. New reference coordinates are centered once and scaled by one factor for the entire solid. One hundred and four new coordinate records cover the twelve additional Archimedeans and all 92 Johnson solids. The dodecahedron and thirteen Catalans are computed as polars. Each mesh owns its data, so one caller can transform it without changing another caller's geometry. The installed include fragment carries provenance and attribution. Regeneration uses Antiprism 0.32 at `c24f0d456d0f14d076a13af318b3574342233ccc`. Normal C++ builds read the checked-in tables. Catalog generator · [Antiprism uniform constructions](https://github.com/antiprism/antiprism/blob/c24f0d456d0f14d076a13af318b3574342233ccc/base/uniform.cc) · [Antiprism Johnson constructions](https://github.com/antiprism/antiprism/blob/c24f0d456d0f14d076a13af318b3574342233ccc/base/johnson.cc)

### Archimedean and Catalan solids

The conventional finite Archimedean family comprises thirteen vertex-transitive convex solids with regular faces of more than one kind. The infinite prism and antiprism series have their own classification. Each Catalan solid is the polar of an Archimedean solid and has congruent faces. Some have different edge lengths. The table is also the lookup map for `solid_info::dual`. Use underscores in C++ enumerators and hyphens in canonical string names. [Archimedean models](https://dmccooey.com/polyhedra/Archimedean.html) · [Catalan models](https://dmccooey.com/polyhedra/Catalan.html)

| Archimedean solid | Catalan dual |
| --- | --- |
| Truncated tetrahedron | Triakis tetrahedron |
| Cuboctahedron | Rhombic dodecahedron |
| Truncated octahedron | Tetrakis hexahedron |
| Truncated cube | Triakis octahedron |
| Rhombicuboctahedron | Deltoidal icositetrahedron |
| Truncated cuboctahedron | Disdyakis dodecahedron |
| Snub cube | Pentagonal icositetrahedron |
| Icosidodecahedron | Rhombic triacontahedron |
| Truncated icosahedron | Pentakis dodecahedron |
| Truncated dodecahedron | Triakis icosahedron |
| Rhombicosidodecahedron | Deltoidal hexecontahedron |
| Truncated icosidodecahedron | Disdyakis triacontahedron |
| Snub dodecahedron | Pentagonal hexecontahedron |

For a face in the plane **n · x = d**, with an outward unit normal and an interior origin, its dual vertex is **n / d**. Supply each maximal planar facet as one ring. A diagonal across a facet would give two identical polar vertices. Walk incident primal faces around each primal vertex to form a dual face. The dual exchanges V and F and preserves E. Izzi assigns dual vertex *i* to primal face *i*, then rescales the complete result to unit maximum radius. This preserves both radial classes of the rhombic dodecahedron. The catalog counts mirror-related forms once. `reflected_mesh` and the explorer's mirror control expose the other hand of the snub solids and their duals. [Native construction](../html/izzi-polyhedra_8h.html) · [Chiral Archimedeans and their duals](https://arxiv.org/abs/1006.3149)

### Johnson solids

The stable identifier is Johnson's number, J1 through J92. All have regular polygonal faces and lack vertex transitivity. J37 and the Archimedean rhombicuboctahedron both have 24 vertices, 48 edges, eight triangles, and eighteen squares. Counts alone cannot tell a caller which one it has. Izzi stores the actual face rings for both. J84 exercises a triangular surface with two vertex valences. J92 combines thirteen triangles, three squares, three pentagons, and one hexagon. [Johnson's original classification](https://www.cambridge.org/core/services/aop-cambridge-core/content/view/5E3FAE0232E2158F93E0A62BB5B1AD39/S0008414X00040177a.pdf/convex-polyhedra-with-regular-faces.pdf) · [Zalgaller's completeness result](https://link.springer.com/book/9781489956712) · [J37](https://dmccooey.com/polyhedra/ElongatedSquareGyrobicupola.html) · [J84](https://dmccooey.com/polyhedra/SnubDisphenoid.html) · [J92](https://dmccooey.com/polyhedra/TriangularHebesphenorotunda.html)

<a id="intersecting-faces-and-the-next-extension"></a>

## Intersecting faces

The implemented `star_surface` preserves each face's directed boundary walk. A pentagram traverses its five corners in star order. Interior crossings do not create additional mesh vertices. The small and great stellated dodecahedra have pentagram faces. The great dodecahedron and great icosahedron have individually simple pentagons and triangles whose faces intersect elsewhere in space. Page 35 shows all four. The 2D diagrams show actual face geometry with both SVG fill rules. In the middle of a pentagram, even-odd leaves a hole and nonzero fills it. The 3D diagrams draw all topological edges. The convex hidden-edge test and unfolding algorithm also accept caller-supplied convex meshes. A `star_surface` has a separate wireframe overload. [Small stellated dodecahedron](https://dmccooey.com/polyhedra/SmallStellatedDodecahedron.html) · [Kepler–Poinsot models](https://dmccooey.com/polyhedra/KeplerPoinsot.html) · [SVG fill-rule definition](https://www.w3.org/TR/SVG2/painting.html#FillRuleProperty)

The second construction is a star prism. Put *n* equally spaced vertices on each of two circles of radius *R*. Advance *k* places for each base edge, then join corresponding edges with rectangles. A single-circuit star requires integers **n ≥ 5**, **2 ≤ k < n/2**, and **gcd(n,k) = 1**. Its independent continuous parameter is **h/R > 0**. It has 2n vertices, 3n edges and n+2 faces. The native constructor takes the height in base-radius units and then applies the common display normalization. The print census includes every admissible pair for n from 5 through 12 at h/R = 1 and shows three heights for {7/3}. The offline explorer accepts n through 101 and h/R from 0.1 through 4. The native formula extends beyond those display ranges. [Star prism and face-plane implementation](../html/izzi-polyhedra_8h.html) · [Print parameter sheet, page 39](../../outputs/polyhedral-atlas/polyhedral-atlas.pdf#page=39)

### Opaque views of directed loops

Give `make_circuit_surface` the original vertices and a list of faces. Each `face_circuits` contains one or more directed loops. A pentagram has one loop, `{0,2,4,1,3}`. A compound hexagram {6/2} has two, `{0,2,4}` and `{1,3,5}`. Supply each starting vertex once. The closing edge is implicit. The constructor checks finite coordinates, vertex indices, nonzero edges, at least three noncollinear points per loop and a common plane for all loops of each face. It preserves face order and traversal direction. Open sheets, concave outlines and self-crossings are allowed. To use an existing star, pass `star.boundary` to the mesh overload. [Native circuits](../html/izzi-polyhedral-circuits_8h.html) · [Example surfaces](../../examples/polyhedral-studies.h)

The two rules differ where the winding count is two. Even-odd leaves the center open. Nonzero fills it. Reversing one loop of the hexagram makes the two contributions cancel in the center under nonzero as well. The last two rows of the [editable SVG](../../outputs/polyhedral-atlas/polyhedral-atlas.svg) show these shapes, an intersecting strip and a star prism. [Print comparison, page 40](../../outputs/polyhedral-atlas/polyhedral-atlas.pdf#page=40)

![Two rows of opaque views below the catalog markers compare the pentagram, the strip through a square, the hexagram and the star prism.](../../outputs/polyhedral-atlas/polyhedral-atlas.svg)

This example names the two faces by their array positions. Face 0 is a square in the plane z = 0. Face 1 is a strip in the plane z = x/2. The palette uses those same indices.

{% raw %}
```cpp
#include <izzi-geometry.h>

int main()
{
  namespace p = izzi::polyhedra;
  const auto sheets = p::make_circuit_surface(
      {{-1,-1,0},{1,-1,0},{1,1,0},{-1,1,0},
       {-2,-0.8,-1},{2,0.2,1},{2,0.8,1},{-2,-0.2,-1}},
      {{{{0,1,2,3}}}, {{{4,5,6,7}}}});
  const p::camera front{0,0}, turned{-std::atan(0.5),0};
  const auto rule = p::face_fill::evenodd;
  const std::array colors{izzi::color_qi{125,205,186}, izzi::color_qi{247,180,98}};
  const izzi::style ink{izzi::color::white, 1, izzi::color::black, 1, 1.5};
  izzi::svg_element page("crossings", {480, 200});
  page.add_element(izzi::make_opaque_polyhedron({120,100}, ink, 50, sheets,
                                               "Front", front, rule, colors));
  page.add_element(izzi::make_opaque_polyhedron({360,100}, ink, 70, sheets,
                                               "Turned", turned, rule, colors));

  for (const auto& run : p::project_edge_visibility(sheets, front, rule))
    if (run.source == p::edge{4,5} && !run.visible)
      return std::abs(run.begin-0.25) < 1e-9 && std::abs(run.end-0.5) < 1e-9 ? 0 : 1;
  return 1;
}
```
{% endraw %}

Each `edge_interval` records the source vertex pair, the start and end fractions and a visibility flag. Fractions run from the lower vertex ID to the higher one. The camera changes where the strip disappears behind the square. The two planes still meet halfway along the strip.

| View of edge 4–5 | Visible | Hidden | Visible again |
| --- | --- | --- | --- |
| Front | 0 to ¼ | ¼ to ½ | ½ to 1 |
| Yaw −atan(½) | 0 to ⅙ | ⅙ to ½ | ½ to 1 |

Use `project_circuits` for the projected source vertices, frontmost triangles and all edge intervals together. The renderer subdivides the projected face planes at crossings, tracks the winding of each face, and clips filled cells where depth order changes. Each source edge is clipped against the triangles and split where visibility changes. Edge-on faces cover no area. Tied edges stay visible and the lower face ID wins a coplanar color tie. All intersection vertices belong to the projection. The original IDs and coordinates remain available for measurement.

The SVG helper uses the style's fill for faces without a palette entry. It draws visible edges by default. Pass `edge_mode::dashed_hidden` after the palette to include hidden pieces. SVG paths carry `data-face` and lines carry `data-edge`, `data-begin` and `data-end`. The PDF identifies the same faces and edge fractions in marked content. [SVG adapter](../html/izzi-svg-polyhedral_8h.html) · [Atlas export](../../examples/polyhedral-atlas.cc)

## Supplying a fold tree

The automatic convex net search stops at 100,000 search states. To choose the folds directly, pass `unfold_with_hinges` a directed tree of **F−1** joins. Each `hinge` names a parent face, a child face and their shared perimeter edge. Exactly one face has no parent. Every other face must be reachable from that root. The order of the edge endpoints and the order of the input records are free.

{% raw %}
```cpp
#include <izzi-geometry.h>
#include <fstream>

int main()
{
  namespace p = izzi::polyhedra;
  const auto box = p::make_mesh(
      {{0,0,0},{2,0,0},{2,1,0},{0,1,0},{0,0,1},{2,0,1},{2,1,1},{0,1,1}},
      {{3,2,1,0},{4,5,6,7},{0,1,5,4},{1,2,6,5},{2,3,7,6},{3,0,4,7}});
  const std::vector<p::hinge> tree{
      {4,1,{6,7}}, {2,0,{0,1}}, {2,3,{1,5}}, {3,4,{2,6}}, {4,5,{3,7}}};
  const auto layout = p::unfold_with_hinges(box, tree);
  std::ofstream out("box-net.svg");
  out << izzi::polyhedral::net(box, tree, "Fold the box");
  return out && layout.hinges.size() == 5 ? 0 : 1;
}
```
{% endraw %}

The layout keeps the mesh's face indices and lengths. It places the earliest input hinge whose parent is ready. If a child overlaps an earlier face, `net_overlap` reports the child's ID in `child` and the lowest conflicting face ID in `placed`. It derives from `std::invalid_argument`. Invalid trees fail before placement. For example, the J20 regression reports face 14 overlapping face 15.

[Page 41](../../outputs/polyhedral-atlas/polyhedral-atlas.pdf#page=41) uses a [32-sided prism](../../examples/polyhedral-studies.h) with 34 faces and 33 joins. Cut the solid lines and fold the dashed lines. The SVG overload prints both copies of a cut and one copy of each fold. The geometry tests also check a 128-sided prism, including edge lengths, hinge endpoint agreement and every pair of face interiors.

## Staging and acceptance

| Stage | Delivery | Acceptance |
| --- | --- | --- |
| 1 · Characterize and preserve | Shipped. Keep the two original marker projections and the five Fuller face orderings. | Native examples produce 12 and 30 lines per group. The five default standalone views and unbound nets match the pre-extension SVGs byte for byte. |
| 2 · General geometry headers | Shipped. Add the umbrella, a focused native include, indexed construction, and a typed, composable group renderer. | A translation unit includes only the native header. Two independently compiled units include the umbrella and link together. |
| 3 · Catalog and duals | Shipped. Complete all five Platonic solids, thirteen Archimedeans, thirteen Catalans, and J1–J92. | Validate every outward ring, edge incidence, normalized extent and family count. Check regularity for regular-faced families, face congruence for Catalans, and polar round trips for named duals. |
| 4 · Nets and publication | Shipped. Return hinge identities with the planar layout and publish the PDF and offline atlas. | Every face preserves its edge lengths. Convex face interiors do not overlap. The fold tree identifies the joins. Every named shape appears in the print census. |
| 5 · Crossing-surface pilot | Shipped. Four Kepler–Poinsot models, star-prism construction, wireframes, face selection and both fill rules. | Verify a pentagram center under both rules, a simple face on an intersecting solid, and the invalid shared-divisor case. |
| 6 · General crossing faces and opaque views | Shipped. Checked multi-loop faces, winding fills, depth-aware edge intervals and optional face colors. | Both views of the intersecting sheets match the calculated intervals. SVG and PDF retain source IDs. [Page 40](../../outputs/polyhedral-atlas/polyhedral-atlas.pdf#page=40) |
| 7 · Larger nets and drawing conveniences | Shipped. A supplied hinge tree bypasses search. The first overlap identifies both faces. SVG prints cuts and folds. | Trees for 32- and 128-sided prisms have F−1 joins, connect every face, preserve lengths and have disjoint interiors. [Page 41](../../outputs/polyhedral-atlas/polyhedral-atlas.pdf#page=41) |

## Reproduce the examples

Run both Make targets from the source checkout.

```sh
make geometry-check
make polyhedral-atlas
```

`geometry-check` compiles the public headers individually and exercises the catalog, automatic and prescribed nets, star surfaces, circuit projection and SVG adapters. `polyhedral-atlas` builds the native renderer and uses Python 3 with ReportLab to write `index.html`, `polyhedral-atlas.pdf` and `polyhedral-atlas.svg` under `outputs/polyhedral-atlas/`. Set `POLYHEDRAL_ATLAS_OUTPUT` to preview all three in another directory. [Make targets and build overrides](../building.md#polyhedra-and-geometry-forms) · [November 29 session](../development/sessions/20261129.non_platonic_geometry.md)

For direct CMake use or to export the native meshes as JSON, the equivalent commands are below. The Python publisher embeds the geometry and controls in one HTML file and draws vector paths and text in the PDF. The catalog generator is needed only when updating reference coordinates. Geometry test · Atlas publisher · Generator and revision pin

```sh
cmake -S . -B build/polyhedra -DBUILD_TESTING=ON
cmake --build build/polyhedra --target izzi_polyhedral_atlas izzi_polyhedra_contract
ctest --test-dir build/polyhedra -L '^geometry-api$' --output-on-failure
build/polyhedra/izzi_polyhedral_atlas --data build/polyhedra/meshes.json
build/polyhedra/izzi_polyhedral_atlas --studies build/polyhedra/studies.json
python3 scripts/build-polyhedral-atlas.py --renderer build/polyhedra/izzi_polyhedral_atlas
```

Read the PDF by family. Pages 2–3 cover the Platonic solids, 4–7 the Archimedeans, 8–11 the Catalans, and 12–34 the Johnson solids in numeric order. Pages 35–39 cover star surfaces and parameters. Pages 40–41 show opaque crossings and the prescribed net. On a convex plate, the left-hand solid lines are cuts and the dashed lines are hinges. On the right, dashed edges are behind the solid. A crossing-surface plate replaces the net with a true face-plane drawing. [Vector PDF](../../outputs/polyhedral-atlas/polyhedral-atlas.pdf) · [Rotatable HTML atlas](../../outputs/polyhedral-atlas/index.html)
