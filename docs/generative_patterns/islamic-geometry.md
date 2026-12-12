# Islamic geometry

## Accepted Izzi API

The two periodic recipes, three bounded patch builders and triangular-net clipper are implemented in the installed C++20 headers. The plate below uses the scene renderer for all fifteen panels. In each multigrid row, the middle window moves one fine edge to the right. The right panel draws the midpoint curves in that same window. [Runnable C++ example](../../examples/islamic-geometry/patches.cc) · [Authored two-window JSON scene](../../examples/islamic-geometry/patch-scene.json)

![One cell and two larger Córdoba grilles, outlined and filled Marrakech rosettes, three girih ink treatments, and translated windows in five- and eight-direction tilings.](islamic-geometry/native-patterns.svg)

### Periodic fields

Use `guilloche::arabesque_spec` with `make_arabesque(origin, spec)`. `resolve_arabesque_topology(spec)` returns the indexed field. `arabesque_periods(spec)` returns two primitive translations in local coordinates, or an empty optional for `girih10`. The entries below use `p = pitch`. [Public scene API](../html/izzi-svg-guilloche_8h.html) · Recipe implementation

| Recipe | Primitive translations | Rectangular wrap |
| --- | --- | --- |
| `star8` | `(p, 0)`, `(0, p)` | Any positive row and column counts |
| `hex6` | `(1.5p, √3p/2)`, `(0, √3p)` | Even columns |
| `semicircle_grille` | `(p, p)`, `(p, −p)` | Even rows and columns |
| `rosette16` | `(p, 0)`, `(p/2, p/2)` | Even rows, any positive column count |
| `girih10` | Finite five-tile patch | One row and one column, wrap disabled |

Set `rectangular_wrap = true` to validate the two rectangular repeat lengths. The default permits odd finite fields. The grille emits one straight bar and one sampled arc of radius `0.4p` per edge, one crown bridge of length `0.2p` per cell and one open boss of radius `0.074p` per vertex. The bars stop at the rims. Construction mode exposes the square graph. Each rosette has sixteen seven-vertex petals, a central star and a satellite of eight pentagons around a smaller star. Its `fill` switch selects filled regions or closed outlines. Its `construction` switch adds the diamond grid and sixteen radial guides independently.

Both recipes use the authored geometry kind `arabesque_field`. The JSON reader, resolved parameter writer, graph synthesis and review catalogue recognize their names. The accessible profile retains valid wrap dimensions. Triangular deformation checks both vectors of the primitive lattice. Existing authored scenes retain their recipe defaults. [Authored schema](../../schemas/izzi.guilloche-scene-1.schema.json) · [JSON and profiles](../html/izzi-svg-guilloche-json_8h.html) · [Graph synthesis](../html/izzi-svg-graph-guilloche_8h.html) · [Review catalogue](../html/izzi-review-catalog_8h.html)

### Bounded patches

Include `<izzi-tiling-patch.h>` and pass a `girih_bowtie_spec`, `penrose_p3_spec` or `ammann_beenker_spec` to `izzi::tiling::make_patch`. The arguments are in world coordinates. `pitch` is one fine edge and `window` is `{xmin, ymin, xmax, ymax}`. The default pitch is one. The multigrid window defaults to `{-4,-3,4,3}` and the girih window to `{-5,-9,5,9}`. A window can be disjoint from the finite girih parent. [Patch builders and result types](../html/izzi-tiling-patch_8h.html)

| Result | How to use it |
| --- | --- |
| `patch.graph` and `patch.placements[f]` | Read the complete source ring and its stable ID at face index `f`. Each pair of directed ports belongs to one ordered side. Its inward unit tangents make angles of 54° and 126° with that side. |
| `patch.fragments` | Draw each visible component. Its `source_face` indexes both arrays. Its `fraction` is the component area divided by the area of the full source tile. A concave tile can yield two components. |
| `patch.parent` and `placement.parent_id` | Recover the coarse girih bow tie and each child’s parent. The builder implements the verified depth of one. Its 43 source children include 18 half tiles in the full parent. |
| `placement.grid` | Read the two crossing families, their integer line numbers and the strip address of each complete corner. A four-grid address uses the first four entries. Source IDs and complete rings survive translations and enlargements of the window at fixed pitch and phase. |

The regular pentagrid uses five phases with sum zero to within `1e-10`. The four-grid accepts four independent phases. Both builders reject a triple crossing in their generating range. Their default phases are the ones in the study. The bounds are in fine-edge units, with window coordinates limited to ten million pitches from the origin. `estimate_patch(spec)` checks candidate crossings, clipped vertices and ink paths before enumeration. Its `ink_points` bound also feeds the guilloche point and SVG-byte budgets. In authored JSON, `candidate_limit`, `clipped_vertex_limit` and `ink_path_limit` can lower the default ceilings of 250,000, 500,000 and 250,000 respectively.

Use `guilloche::make_tiling_patch(origin, spec)` or JSON geometry kind `tiling_patch` with a required `rule`. Construction ink draws each visible tile boundary once. Fine ink draws the registered girih straps or sampled rhomb curves. Combined girih ink adds the parent’s straps to the children. Combined multigrid ink overlays curves on the construction. For a minimal authored geometry, supply `{"id":"window","kind":"tiling_patch","rule":"penrose_p3"}`. Native ink resolver · [Complete JSON example](../../examples/islamic-geometry/patch-scene.json)

### Triangular nets

Include `<izzi-tiling.h>` to place the field on an existing closed triangular mesh and its unfolded layout.

```cpp
auto mesh = izzi::polyhedra::convex_mesh("icosahedron");
auto net = izzi::polyhedra::unfold_with_hinges(mesh);
const auto& face = mesh.faces.front();
const auto edge = izzi::polyhedra::sub(mesh.vertices[face[1]], mesh.vertices[face[0]]);

izzi::tiling::penrose_p3_spec spec;
spec.pitch = std::hypot(edge[0], edge[1], edge[2]) / 4.3;
spec.window = izzi::tiling::bounds(net);
auto patch = izzi::tiling::make_patch(spec);
auto result = izzi::tiling::clip_to_net(patch, mesh, net);
```

Each `result.fragments` entry names the tile and mesh face. Its barycentric weights are in the vertex order of `mesh.faces[mesh_face_id]`. Multiply them by the three flat corners to draw the net or by the three mesh vertices to recover the folded polygon. Each `result.edges` entry identifies a physical edge by its sorted mesh vertex IDs and retains both planar copies. On either copy, `t = 0` is the smaller ID and `t = 1` the larger. `fully_covered` distinguishes a complete ruler from a window that reaches only part of an edge. If a ruler follows a shared tile edge, `tile_id` records the local fragment and `edge_neighbor` the opposite owner. That pair matches in either order. Interval endpoints use a tolerance of `1e-8` in dimensionless `t`. [Net clipper and interval types](../html/izzi-tiling_8h.html)

The illustrated Fuller fixture centers the net, rotates it by 11° and scales an edge to 4.3 fine units. Its 416 fragments cover all twenty faces. Nineteen hinge signatures match and eleven cut signatures differ. The example above uses the original net orientation, including a hinge that follows tile boundaries. [Reference plate](islamic-geometry/fuller.svg) · Native geometry and folded-endpoint tests
