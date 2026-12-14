# Islamic geometry revisited

[Manual](../../../index.md) › [Patterns](index.md)

The pierced screen in the Córdoba photographs is a good first addition to Izzi’s `arabesque` family. Its smallest useful construction is one edge carrying a straight bar and a semicircle. Reverse the semicircle on the next edge and a four-cell square explains the whole screen. The existing `star8` recipe supplies a square grid. The new `semicircle_grille` recipe gives each edge a direction, a bar and a semicircle.

The Isfahan study leads to a different API decision. One large girih bow tie contains parts of 43 smaller tiles. A tile can straddle the boundary of its parent. A Penrose rhomb can likewise straddle two triangles on a Fuller net. Izzi now preserves the complete tile’s identity when drawing either fragment. Seven illustrated studies record the sources and constructions. An eighth plate renders the accepted C++ APIs. [Implemented API and native examples](#accepted-izzi-api)

## 1. Six constructions from three photo collections

The source survey covered the 168 Marrakech, 234 Granada and 118 Córdoba JPEGs in the supplied 2007 folders. The filenames identify six selected architectural details. Each plate pairs a crop with a construction and a finished field or ornament. The archive’s `spain_grenada` spelling is preserved in the manifest. Crop boxes are pixel coordinates in the EXIF-oriented original, measured from the upper left with the right and bottom limits excluded. The manifest also records the original file hashes. [Photo manifest](islamic-geometry/sources.tsv)

### Marrakech · a wheel and a cube

![Marrakech details with their constructions. Sixteen dark petals surround a green star, while three tones of lozenge make a separate surface read as cubes.](islamic-geometry/marrakech.svg)

In **DSC_0035**, start at the horizontal black petal to the right of the green center. Four equal turns take it to the vertical petal above. Across the full turn there are sixteen. Each has a narrow inner end and a broad shoulder. White strips separate them, and small ochre pieces and dark stars occupy the spaces between larger wheels. In the redraw a single petal turns through multiples of 22.5°. The relative radii, satellite shapes and staggered field spacing are design choices. The local sixteenfold division can sit on a repeating field. The Met’s Moroccan Court gives a documented parallel for this use of cut, glazed tilework, or *zellij*, in North Africa and southern Spain. [The Met’s Moroccan Court](https://www.metmuseum.org/learn/educators/curriculum-resources/art-of-the-islamic-world/unit-three/featured-works-of-art/image-12)

In **DSC_0015**, cover one of the three colors and the impression of depth weakens. Three 60°/120° rhombi meet at a common vertex and fill a hexagon. Translate that hexagon on a triangular lattice and keep the fill attached to each face orientation. This makes an economical two-dimensional cube pavement and a control for the later rhomb tilings. Contrasting lozenge grids also produced an illusion of depth in Roman mosaics, including the Lod pavement of around 300 CE. [The Met on the Lod mosaic](https://www.metmuseum.org/perspectives/the-roman-mosaic-from-lod-israel)

### Granada · a field and a frieze

![A carved panel with overlapping rows of arches and a tiled frieze of dark serrated wedges, each beside its construction and repeat.](islamic-geometry/granada.svg)

**DSC_0339** shows rows of carved crowns above small compartments. A crown in the row below sits under the gap between two above. The study draws one arch with a curved foot on each side, advances one pitch along a row, then shifts the next row half a pitch. Two rows restore the horizontal registration. The curls inside the compartments could take a separate foliate fill. The Alhambra museum describes Nasrid plaster panels in which geometric straps, vegetal infill and inscriptions occupy identifiable parts of the composition. [Patronato de la Alhambra on Generalife plasterwork](https://www.alhambra-patronato.es/yeserias-generalife)

In **DSC_0451**, follow the edge of a black wedge upward between the green rails. It turns inward at every tooth. The pale interval narrows in the opposite direction. The redraw uses seven courses and reflects one sawtooth flank about the centerline. One pitch suffices for a repeating border. Course count, band height and end cropping can change independently of the repeat along the wall.

### Córdoba · a screen and an arch

![Two-by-two semicircle grille and an eccentric striped horseshoe arch, compared with the source photographs.](islamic-geometry/cordoba.svg)

The small round holes in **DSC_0107** mark the grid vertices. Between holes, a straight bar and a curved one enclose an opening. A short bar bridges the crowns of two facing semicircles. Trace alternate rows and the bridges turn a quarter turn. In the model the horizontal and vertical edges each alternate their bulge according to the parity of row plus column. With pitch `p` and radius `0.4p`, the bridge spans `0.2p`. Both diagonal translations `(p, p)` and `(p, −p)` preserve the pattern. A rectangular sample can wrap at `2p` in either axis. A half-circle added independently to every square would double the ink along shared bars.

In **DSC_0209**, the red and pale wedges run from the inner arch to the outer one. The opening keeps curving inward below its greatest width. Draw the inner and outer arcs from separate centers, cut both at the same spring line, and join corresponding angular divisions. The model uses 21 wedges, a 240° outer sweep and an inner center displaced downward by 0.18 outer radii. These are construction parameters. The dated folder identifies the photographic collection. The Mosque–Cathedral’s account of al-Hakam II’s expansion supplies regional context for the architectural vocabulary. [Córdoba monument history](https://mezquita-catedraldecordoba.es/en/descubre-el-monumento/el-edificio/ampliacion-de-alhaken-ii/)

## 2. Girih at two scales

Izzi’s `girih10` already assembles a decagon, pentagon, rhombus, elongated hexagon and concave bow tie with equal side lengths. Its public topology records shared edges. The ornament sends two lines into a tile from each edge midpoint, at 54° and 126° to the directed edge. Its five-face boundary is a useful baseline. [Izzi’s current arabesque recipes](index.md#islamic-geometric-arabesque) · [Existing five-tile plate](guilloche-enrichment/plates/arabesque-girih10-ornament.svg)

**What the building can establish.** At Darb-i Imam in Isfahan, two scales of strapwork can be followed across a spandrel. In 2007 Peter Lu and Paul Steinhardt interpreted the design through subdivision and identified a close correspondence with Penrose arrangements, including local mismatches. Peter Cromwell’s survey gives a competing construction for this tympanum in which the smaller pattern fills compartments. Luc Lauwers also distinguishes the shrine’s 1453 date from the panel, which he dates to 1715–1717. The finite ornament supports comparison of these constructions. An infinite extension and an artisan’s intended method both require additional evidence. [Lu and Steinhardt](https://paulsteinhardt.org/islamic-tilings/) · [Cromwell](https://link.springer.com/article/10.1007/s00004-015-0280-6) · [Lauwers](https://link.springer.com/article/10.1007/s00004-018-0391-y)

**How far to look for a repeat.** At the late twelfth-century Gunbad-i Kabud tower in Maragha, Lu and Steinhardt’s reconstruction spans two façade panels before its unit repeats. A photograph of a single panel would miss that translation. Carol Bier identifies the tower itself as ten-sided and asks how its plan, brick pattern and inscriptions work together. For Izzi this suggests an example with two independently movable boundaries, one for the sampled ornament and one for the architectural panel. [Lu and Steinhardt, figure 2 and discussion](https://paulsteinhardt.org/wp-content/uploads/2023/01/LuSteinhardt2007.pdf#page=2) · [Bier on the Maragha tower](https://archive.bridgesmathart.org/2011/bridges2011-497.html)

![A girih bow tie shown as an unbroken parent, a partition of green decagons, ochre elongated hexagons and blue bow ties, and a superposition of parent and child strapwork.](islamic-geometry/girih.svg)

**What the plate constructs.** Take the bow-tie parent from the published modern three-tile rule. Set a child side to 1 and the parent side to `2φ³ ≈ 8.4721`, where `φ = (1 + √5)/2`. Starting at the decagon in the waist, join equal sides toward the upper left shoulder. Reflect that quadrant about both axes. Six decagons and twelve elongated hexagons cross the perimeter exactly halfway. The last panel puts Izzi’s resolved midpoint strokes on the full children, clips their ink at the parent boundary, then draws the coarse strap in gold. This is one substitution of the bow tie. The other two parent rules are needed for arbitrary further levels. [Tennant’s construction study](https://archive.bridgesmathart.org/2008/bridges2008-297.html) · [Illustrated three-tile substitution](https://tilings.math.uni-bielefeld.de/substitution/darb-i-imam-shrine/)

| Child tile | Whole | Half at the boundary | Area in units of that child |
| --- | ---: | ---: | ---: |
| Decagon | 3 | 6 | 6 |
| Elongated hexagon | 8 | 12 | 14 |
| Bow tie | 14 | 0 | 14 |

The 25 whole tiles and 18 half tiles cover the parent. Their union and their summed areas agree to within `10⁻⁷` square child-side units. Each common edge has two opposed pairs of strap tangents. These are reproducible claims about a bounded drawing.

**An Islamic-geometric ornament on an aperiodic field.** The dark panel in the next plate takes the same two contact angles to the thick and thin Penrose rhombi. A cubic joins consecutive edge midpoints inside each rhomb. Its two controls fix the entering and leaving tangents, so either neighbor continues both strokes. Gold picks out the decoration on one ribbon of rhombi. This is an original contemporary decoration with a specified aperiodic support. Its construction and historical attribution can be stated separately. [Penrose tilings and their matching constraints](https://en.wikipedia.org/wiki/Penrose_tiling)

## 3. Penrose and Clark Richert

A plane pattern repeats periodically when two independent translations carry the entire pattern onto itself. A Penrose tiling has no nonzero translational period, yet its finite arrangements recur. Aperiodicity here belongs to the rule governing the infinite tiling. A finite crop can exhibit a matched patch, a local rotation or a mismatch. None of those observations alone decides what happens everywhere in the plane. Penrose’s kite-and-dart version (P2) uses a concave tile and a convex one. The rhomb version (P3) gives Izzi four equal edges per face and two acute angles to recognize. The same two unmarked rhomb shapes also admit periodic arrangements. [Aperiodic tiling](https://en.wikipedia.org/wiki/Aperiodic_tiling) · [Penrose rhombs, matching and construction](https://en.wikipedia.org/wiki/Penrose_tiling)

![A regular pentagrid, the red ribbon obtained from one line, a gold-and-green curved strap field on the same rhombi, and a separate fivefold projection of a rhombic triacontahedron.](islamic-geometry/pentagrid.svg)

To make the upper pair, draw five families of equally spaced lines with unit normals `uⱼ` at multiples of 72°. A line has equation `z·uⱼ + γⱼ = k`. Use offsets `(0.071, 0.197, 0.313, −0.229, −0.352)`, which sum to zero. At an ordinary crossing of two lines there are four adjacent regions. Label each region by its five strip indices `Kⱼ = ceil(z·uⱼ + γⱼ)`. Map the label to `Σ Kⱼuⱼ`. The four mapped points form one unit-edge rhomb. The example rejects a three-line crossing where that choice would be ambiguous. This follows de Bruijn’s 1981 construction of Penrose’s 1970s tilings. [De Bruijn, *Algebraic theory of Penrose’s non-periodic tilings of the plane I*](https://doi.org/10.1016/1385-7258(81)90016-0)

The 8 × 6 window meets **48 thick and 31 thin rhombi**, with acute angles of 72° and 36° respectively. Follow the red grid line and its successive crossings become the red ribbon at right. The two strip indices that change at a crossing identify its pair of edge directions. Keeping all five integer indices makes a shared vertex recognizable when the window grows. The finite count depends on the window and its position.

Clark Richert places his fivefold investigations at Drop City in the 1960s. In the statement accompanying *Phi Regions* (2007), *AC Triacon* (2008) and *Star Pants* (2013), he describes planar projections of triacontahedral modules and the play between local order and asymmetry. Izzi can give the artist control over which relationships come forward. In our plate the gold ribbon singles out a connected sequence in the plane. Beside it, a camera looks along a five-valent vertex of Izzi’s 30-faced rhombic triacontahedron. The red point marks that axis. Before projection the long and short diagonals on each of the 30 faces have ratio φ, a concrete instance of the golden proportion Richert discusses. Turning the camera changes the projected faces. Changing pentagrid phase changes the planar neighborhood. These two operations furnish independent experiments for a Richert-inspired study. [Richert’s biography](https://www.clarkrichert.com/) · [Richert’s *Quasi-Symmetries* statement and paintings](https://www.clarkrichert.com/quasisymmetries)

## 4. Folding the field onto Fuller geometries

The September World Game study recovered a chart key with several quantities per triangular record, alongside map overlays and polyhedral drawings. The December triangle study identified a particularly good physical test on the Fuller–Shoji Sadao map sheet. A coastline crosses from one triangular face to another, and a cut puts two copies of the same edge in different places on paper. The original file, the expanded reading and the photographed map make the comparison traceable. [September brief](../../development/sessions/20260920.buckminister_fuller_archive_2.md) · [World Game archive reading](../../development/sessions/20260920.buckminister_fuller_archive_2_explore.md) · [December triangle study](../../development/sessions/20261205.constructing_with_triangles_v2.md) · [Map photograph](../../development/sessions/20261205.constructing_with_triangles_v2/sources/AGC_20260302_123521323.jpg) · [Buckminster Fuller Institute on Sadao’s contribution](https://www.bfi.org/about-fuller/big-ideas/dymaxion-map/)

![A Penrose field clipped to an unfolded icosahedron and carried onto its folded faces. Two pairs of rulers show matching hinge intersections and mismatching cut intersections.](islamic-geometry/fuller.svg)

Start with the native icosahedron and its `unfold_with_hinges` layout. Lay a single Penrose field over the sheet, with a mesh side spanning 4.3 rhomb sides at an 11° rotation. Clip each intersecting rhomb against each triangular face. Express each new point as three barycentric weights in that face and apply the weights to its three original spatial vertices. The result has **416 fragments on 20 faces**. A shared mesh edge gets a coordinate `t` running from the lower vertex ID to the higher ID. Both adjacent faces can now report which source tile owns each interval along that edge. [Native mesh and unfolding API](../../html/izzi-polyhedra_8h.html) · [Study geometry](../../../examples/islamic-geometry/geometry.py)

On the red hinge `(0, 2)`, faces 0 and 1 report the same tiles at the same intervals. On the blue cut `(0, 10)`, faces 3 and 4 meet again in space with different tile boundaries. All **19 hinges** agree and all **11 cuts** have different signatures in this field. The historic map supplies the seam question for this original whole-face net. Five equilateral triangles meet at each icosahedral vertex, leaving a 60° angular deficit in the flat development. A design that needs seamless marks over the entire solid could prescribe its ports by physical mesh-edge ID before filling the faces. The resulting distortion or rerouting would be part of the design.

Two other Fuller applications follow directly from the archive. On the **World Chart**, retain the place, time, field and denominator of each record. A clipped texture can identify a category in one field while the original area or glyph continues to encode its quantity. Tile fragments with the same source ID still belong to the same record. On the **triangle-sphere** drawing, lift a matched edge point to its native face first, then radially project it to the sphere. Sample each curved trace before clipping at the visible limb. A flat net, a folded solid and a sphere could share the same marked crossing through all three views. [Chart key photograph](../../development/sessions/20261205.constructing_with_triangles_v2/sources/AGC_20260302_112028761.jpg) · [Triangle-sphere photograph](../../development/sessions/20261205.constructing_with_triangles_v2/sources/AGC_20260302_123322431.jpg) · [Izzi spherical edge paths](../../html/izzi-svg-radial-fill-triangle_8h.html)

## 5. Three related families worth adding

![A square-and-rhomb Ammann–Beenker field, a two-length Fibonacci frieze at six depths, and 125 pinwheel triangles colored by handedness.](islamic-geometry/extensions.svg)

| Family | Historical context | What the example adds to Izzi |
| --- | --- | --- |
| **Ammann–Beenker** | Robert Ammann found the A5 tiles in 1977. Frans Beenker described the algebraic and projection construction in 1982. The inflation factor is `1 + √2`. [Tilings Encyclopedia](https://tilings.math.uni-bielefeld.de/substitution/ammann-beenker/) | Four line directions at 45° intervals produce squares and 45° rhombi. The local eight-direction vocabulary makes a particularly good companion to periodic `star8`. The plate uses a regular shifted four-grid and the same strip-address builder as the pentagrid. |
| **Fibonacci border** | The counting sequence appears in Leonardo of Pisa’s *Liber abaci* (1202). Its two-length tiling is a modern one-dimensional model of quasiperiodic order. [Mathematical Association of America](https://old.maa.org/node/841546) · [Fibonacci tiling](https://tilings.math.uni-bielefeld.de/substitution/fibonacci/) | Substitute `L → LS`, `S → L` with lengths `φ` and `1`. The six rows show depths 0–5 scaled to the same span. The last row contains eight long and five short intervals. The two open Granada friezes below use the same thirteen merlons. Their centers sit halfway along equal or Fibonacci intervals, with both rails scaled to the same length. |
| **Conway–Radin pinwheel** | John Conway devised the triangular construction. Charles Radin studied its tilings and matching rules in the 1990s. Successive substitutions introduce orientations dense around the circle. [Pinwheel rule and Radin references](https://tilings.math.uni-bielefeld.de/substitution/pinwheel/) | Dissect a right triangle with legs 1 and 2 into five similar triangles at scale `1/√5`, allowing both hands. Three levels give 125 leaves. This would give Izzi’s triangle studies a refinement that changes orientation at every scale. The two fills indicate handedness. |

<a id="proposed-izzi-api"></a>

## Accepted Izzi API

The two periodic recipes, three bounded patch builders and triangular-net clipper are implemented in the installed C++20 headers. The plate below uses the scene renderer for all fifteen panels. In each multigrid row, the middle window moves one fine edge to the right. The right panel draws the midpoint curves in that same window. [Runnable C++ example](../../../examples/islamic-geometry/patches.cc) · [Authored two-window JSON scene](../../../examples/islamic-geometry/patch-scene.json)

![One cell and two larger Córdoba grilles, outlined and filled Marrakech rosettes, three girih ink treatments, and translated windows in five- and eight-direction tilings.](islamic-geometry/native-patterns.svg)

### Periodic fields

Use `guilloche::arabesque_spec` with `make_arabesque(origin, spec)`. `resolve_arabesque_topology(spec)` returns the indexed field. `arabesque_periods(spec)` returns two primitive translations in local coordinates, or an empty optional for `girih10`. The entries below use `p = pitch`. [Public scene API](../../html/izzi-svg-guilloche_8h.html) · Recipe implementation

| Recipe | Primitive translations | Rectangular wrap |
| --- | --- | --- |
| `star8` | `(p, 0)`, `(0, p)` | Any positive row and column counts |
| `hex6` | `(1.5p, √3p/2)`, `(0, √3p)` | Even columns |
| `semicircle_grille` | `(p, p)`, `(p, −p)` | Even rows and columns |
| `rosette16` | `(p, 0)`, `(p/2, p/2)` | Even rows, any positive column count |
| `girih10` | Finite five-tile patch | One row and one column, wrap disabled |

Set `rectangular_wrap = true` to validate the two rectangular repeat lengths. The default permits odd finite fields. The grille emits one straight bar and one sampled arc of radius `0.4p` per edge, one crown bridge of length `0.2p` per cell and one open boss of radius `0.074p` per vertex. The bars stop at the rims. Construction mode exposes the square graph. Each rosette has sixteen seven-vertex petals, a central star and a satellite of eight pentagons around a smaller star. Its `fill` switch selects filled regions or closed outlines. Its `construction` switch adds the diamond grid and sixteen radial guides independently.

Both recipes use the authored geometry kind `arabesque_field`. The JSON reader, resolved parameter writer, graph synthesis and review catalogue recognize their names. The accessible profile retains valid wrap dimensions. Triangular deformation checks both vectors of the primitive lattice. Existing authored scenes retain their recipe defaults. [Authored schema](../../../schemas/izzi.guilloche-scene-1.schema.json) · [JSON and profiles](../../html/izzi-svg-guilloche-json_8h.html) · [Graph synthesis](../../html/izzi-svg-graph-guilloche_8h.html) · [Review catalogue](../../html/izzi-review-catalog_8h.html)

### Bounded patches

Include `<izzi-tiling-patch.h>` and pass a `girih_bowtie_spec`, `penrose_p3_spec` or `ammann_beenker_spec` to `izzi::tiling::make_patch`. The arguments are in world coordinates. `pitch` is one fine edge and `window` is `{xmin, ymin, xmax, ymax}`. The default pitch is one. The multigrid window defaults to `{-4,-3,4,3}` and the girih window to `{-5,-9,5,9}`. A window can be disjoint from the finite girih parent. [Patch builders and result types](../../html/izzi-tiling-patch_8h.html)

| Result | How to use it |
| --- | --- |
| `patch.graph` and `patch.placements[f]` | Read the complete source ring and its stable ID at face index `f`. Each pair of directed ports belongs to one ordered side. Its inward unit tangents make angles of 54° and 126° with that side. |
| `patch.fragments` | Draw each visible component. Its `source_face` indexes both arrays. Its `fraction` is the component area divided by the area of the full source tile. A concave tile can yield two components. |
| `patch.parent` and `placement.parent_id` | Recover the coarse girih bow tie and each child’s parent. The builder implements the verified depth of one. Its 43 source children include 18 half tiles in the full parent. |
| `placement.grid` | Read the two crossing families, their integer line numbers and the strip address of each complete corner. A four-grid address uses the first four entries. Source IDs and complete rings survive translations and enlargements of the window at fixed pitch and phase. |

The regular pentagrid uses five phases with sum zero to within `1e-10`. The four-grid accepts four independent phases. Both builders reject a triple crossing in their generating range. Their default phases are the ones in the study. The bounds are in fine-edge units, with window coordinates limited to ten million pitches from the origin. `estimate_patch(spec)` checks candidate crossings, clipped vertices and ink paths before enumeration. Its `ink_points` bound also feeds the guilloche point and SVG-byte budgets. In authored JSON, `candidate_limit`, `clipped_vertex_limit` and `ink_path_limit` can lower the default ceilings of 250,000, 500,000 and 250,000 respectively.

Use `guilloche::make_tiling_patch(origin, spec)` or JSON geometry kind `tiling_patch` with a required `rule`. Construction ink draws each visible tile boundary once. Fine ink draws the registered girih straps or sampled rhomb curves. Combined girih ink adds the parent’s straps to the children. Combined multigrid ink overlays curves on the construction. For a minimal authored geometry, supply `{"id":"window","kind":"tiling_patch","rule":"penrose_p3"}`. Native ink resolver · [Complete JSON example](../../../examples/islamic-geometry/patch-scene.json)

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

Each `result.fragments` entry names the tile and mesh face. Its barycentric weights are in the vertex order of `mesh.faces[mesh_face_id]`. Multiply them by the three flat corners to draw the net or by the three mesh vertices to recover the folded polygon. Each `result.edges` entry identifies a physical edge by its sorted mesh vertex IDs and retains both planar copies. On either copy, `t = 0` is the smaller ID and `t = 1` the larger. `fully_covered` distinguishes a complete ruler from a window that reaches only part of an edge. If a ruler follows a shared tile edge, `tile_id` records the local fragment and `edge_neighbor` the opposite owner. That pair matches in either order. Interval endpoints use a tolerance of `1e-8` in dimensionless `t`. [Net clipper and interval types](../../html/izzi-tiling_8h.html)

The illustrated Fuller fixture centers the net, rotates it by 11° and scales an edge to 4.3 fine units. Its 416 fragments cover all twenty faces. Nineteen hinge signatures match and eleven cut signatures differ. The example above uses the original net orientation, including a hinge that follows tile boundaries. [Reference plate](islamic-geometry/fuller.svg) · Native geometry and folded-endpoint tests

The Granada crown and merlon, cube pavement, striped arch and two open friezes remain named drawing examples. The pinwheel example records child and parent IDs, winding and metric scale at each subdivision. Depth three has 125 leaves. At the first subdivision, two children preserve the seed’s hand and three reverse it. [Architectural constructions](../../../examples/islamic-geometry/fieldwork.py) · [Substitution examples](../../../examples/islamic-geometry/geometry.py) · [Frieze and pinwheel plate](islamic-geometry/extensions.svg)

### Reproduce the studies

The checked-in SVGs open offline. The source-study example obtains the girih topology and resolved strokes, triacontahedron, icosahedron and net from the public C++20 API. The plate generator uses Python 3.10 or newer, NumPy and Shapely 2. Pillow and the photo archive are needed only to rebuild the three city plates. Run from the repository root. [Native example](../../../examples/islamic-geometry/models.cc) · [Plate generator](../../../examples/islamic-geometry/studies.py) · [Study tests](../../../examples/islamic-geometry/test_geometry.py)

```sh
cmake -S . -B build/cmake
cmake --build build/cmake --target izzi_islamic_geometry_models izzi_islamic_geometry_patches \
  izzi_tiling_patch_contract izzi_guilloche_enrichment izzi_graph_guilloche_synthesis
build/cmake/izzi_islamic_geometry_patches build/cmake/native-patterns.svg
ctest --test-dir build/cmake --output-on-failure -R '^(tiling\.|guilloche\.enrichment$|guilloche\.enrichment\.schema$|graph\.guilloche-synthesis$)'
python3 -m unittest discover -s examples/islamic-geometry -v
python3 examples/islamic-geometry/studies.py \
  --models build/cmake/izzi_islamic_geometry_models \
  --out build/islamic-geometry
```

To reproduce all seven source-study plates, add `--photos /home/bkoz/mounts/bkoz-auteuil/personal/photo.year/2007` to the last command. It checks the six original hashes before embedding the architectural crops. The four mathematical plates check their geometry as they draw, including the registered native girih strokes and the folded edge intervals. The independent unit tests also exercise singular grids, stability when enlarging the window and substitution counts. The existing library contracts are guilloche enrichment and triangle patterns.
