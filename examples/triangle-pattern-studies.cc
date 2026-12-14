// SPDX-License-Identifier: GPL-3.0-or-later
#include "izzi-svg-radial-fill-triangle.h"
#include "izzi-svg-render-basics.h"
#include "triangle-coordinate-studies.h"
#include <fstream>
#include <iostream>
#include <string_view>

namespace tf = izzi::triangle_fills;
namespace ph = izzi::polyhedra;

namespace {
constexpr izzi::color_qi ink{35,54,61}, teal{45,135,133}, ochre{221,158,77},
                        coral{190,91,70}, paper{249,246,237};
constexpr izzi::style pen{izzi::color::none, 0, ink, 1, 1.4};

void start(std::ostream& out, int height, std::string_view title, std::string_view desc)
{
  out << std::format(R"svg(<svg xmlns="http://www.w3.org/2000/svg" width="1100" height="{}" viewBox="0 0 1100 {}" role="img" aria-labelledby="title desc">
<title id="title">{}</title><desc id="desc">{}</desc>
<rect width="1100" height="{}" fill="#f9f6ed"/>
<style>
text {{font-family:system-ui,sans-serif;fill:#23363d}}
.title {{font:38px Georgia,serif}} .heading {{font-size:19px;font-weight:600}}
.caption {{font-size:14px;fill:#465b61}} .key {{font-size:14px;text-anchor:middle}}
.rule {{stroke:#b9b4a6;fill:none}}
</style>
<text class="title" x="34" y="52">{}</text><path class="rule" d="M34 75H1066"/>
)svg", height, height, title, desc, height, title);
}

void text(std::ostream& out, int x, int y, std::string_view value, std::string_view css = "caption")
{
  out << std::format("<text class=\"{}\" x=\"{}\" y=\"{}\">{}</text>\n", css, x, y, value);
}

void archive_plate(std::ostream& out)
{
  start(out, 660, "Five triangle constructions",
        "A field of whole cells, nested contours, a clipped three-ring aperture, two sampling densities for a spherical icosahedron, and an unfolded net.");
  out << R"svg(<defs>
<linearGradient id="net-wash" gradientUnits="userSpaceOnUse" x1="610" y1="0" x2="1010" y2="0">
  <stop stop-color="#276b74"/><stop offset=".45" stop-color="#80b2a3"/><stop offset=".73" stop-color="#edc982"/><stop offset="1" stop-color="#ba634d"/>
</linearGradient>
<radialGradient id="ring-fade" gradientUnits="userSpaceOnUse" cx="897" cy="224" r="77">
  <stop offset=".55" stop-color="white"/><stop offset="1" stop-color="#777"/>
</radialGradient>
<mask id="aperture-fade" maskUnits="userSpaceOnUse" x="818" y="145" width="158" height="158"><circle cx="897" cy="224" r="78" fill="url(#ring-fade)"/></mask>
</defs>
)svg";
  text(out, 36, 110, "TFS-02 · Triangular field", "heading");
  text(out, 392, 110, "TFS-03 · Nested contours", "heading");
  text(out, 751, 110, "TFS-05 · Circular aperture", "heading");
  const auto field = tf::project(tf::triangular_field{{6,0,1},4}, {{188,148},177});
  out << "<g id=\"triangular-field\" data-card=\"triangular-field\" data-view-box=\"90 139 196 172\" aria-label=\"Six rows in sector 4\">"
      << tf::render(field, [](auto& p, const auto& f) {
    const auto color = izzi::combine_color_qi(ochre, 7-f.ring, teal, f.ring);
    p.add_style({color,1,ink,1,.65});
  }).str() << "</g>\n";
  const auto contours = tf::project(tf::nested_contours{5,.5}, {{543,244},94});
  out << "<g id=\"nested-contours\" data-card=\"nested-contours\" data-view-box=\"452 140 182 161\" aria-label=\"Five midpoint triangles\">"
      << tf::render(contours, [](auto& p, const auto& f) {
    p.add_style({izzi::color::none,0,f.id % 2 ? teal : ink,1,2.0});
  }).str() << "</g>\n";
  out << "<g data-card=\"circular-aperture\" data-view-box=\"812 139 170 170\" aria-label=\"Three rings clipped to one disk\">"
      << "<circle cx=\"897\" cy=\"224\" r=\"77\" fill=\"#efe6cf\" stroke=\"#b7a88c\"/>\n"
      << "<g id=\"circular-aperture\" mask=\"url(#aperture-fade)\">"
      << tf::render(tf::circular_aperture{1.1,.78}, {897,224}, 77, "ring-window",
                    {izzi::color::none,0,teal,1,5}, {izzi::color::none,0,ink,1,2.4}).str()
      << "</g></g>\n";
  text(out, 188, 327, "Six rows of complete cells", "key");
  text(out, 543, 327, "Each level meets three midpoints", "key");
  text(out, 897, 327, "Three rings share one radial fade", "key");
  out << "<path class=\"rule\" d=\"M34 349H1066\"/>\n";
  text(out, 36, 384, "TFS-08 · Spherical frame", "heading");
  text(out, 568, 384, "TFS-09 · Unfolded net strip", "heading");
  const auto ico = ph::convex_mesh(ph::solid_id::icosahedron);
  for (const auto& [x, steps] : {std::pair{150,1}, std::pair{392,24}})
    {
      const auto card = steps == 24 ? " data-card=\"spherical-frame\" data-view-box=\"301 410 182 182\" aria-label=\"24 segments per visible edge\"" : "";
      out << std::format("<g id=\"sphere-{}\"{}><circle cx=\"{}\" cy=\"501\" r=\"82\" fill=\"#d3e3d9\" stroke=\"#738e88\"/>\n", steps, card, x);
      const auto arcs = tf::spherical_edges(ico, steps, {{double(x),501},82,{.38,-.27}});
      for (const auto& arc : arcs) out << izzi::make_polyline(arc, pen).str();
      out << "</g>\n";
      text(out, x, 624, steps == 1 ? "1 segment per visible edge" : "24 segments per visible edge", "key");
    }
  const auto net = tf::net_strip(ico, {{817,502},117});
  out << "<g id=\"net-strip\" data-card=\"net-strip\" data-view-box=\"691 401 252 202\" aria-label=\"Twenty faces, one shared wash\" stroke=\"#23363d\" stroke-width=\"1.1\">"
      << tf::render(net, [](auto& p, const auto&) { p.add_fill("net-wash"); }).str() << "</g>\n";
  text(out, 817, 624, "One wash across twenty hinged faces", "key");
  out << "</svg>\n";
}

// The section is convex. The folded panels lie on the boundary of a convex
// hull, so the reverse sides visible through the opening can be painted first.
enum class subject { section, wings, lattice };

izzi::group_element surface(const std::vector<triangle_studies::panel>& panels,
                           tf::placement at, subject shape)
{
  tf::drawing drawing;
  for (const auto& [id, points] : panels)
    {
      const auto normal = ph::rotate(ph::unit(ph::cross(ph::sub(points[1], points[0]),
                                                        ph::sub(points[2], points[0]))), at.view);
      if (std::abs(normal[2]) < 1e-12 || (shape != subject::wings && normal[2] < 0)) continue;
      tf::projected_face face{id,0,normal,{},false};
      const auto [cx, cy] = at.center;
      for (auto p : points)
        {
          const auto [x,y,z] = ph::rotate(p, at.view);
          face.vertices.push_back({cx+at.radius*x, cy-at.radius*y, z});
        }
      drawing.push_back(std::move(face));
    }
  std::stable_partition(drawing.begin(), drawing.end(), [](const auto& f) { return f.normal[2] < 0; });
  constexpr std::array palette{teal, ochre, coral, izzi::color_qi{105,146,165}};
  return tf::render(drawing, [&](auto& p, const auto& f) {
    if (shape == subject::lattice)
      {
        const auto base = f.id % 2 ? teal : izzi::color_qi{89,155,142};
        const auto shade = izzi::combine_color_qi(base, 1, f.normal[0] > 0 ? ochre : ink,
                                                  1.8 * std::abs(f.normal[0]));
        p.add_style({shade,1,ink,1,.48});
        return;
      }
    const auto base = palette[shape == subject::wings ? f.id : f.id/2];
    const auto shade = izzi::combine_color_qi(base, 1, paper, .16 + .34*std::abs(f.normal[2]));
    p.add_style({shade,1,ink,1,1.3});
  });
}

void coordinate_plate(std::ostream& out)
{
  start(out, 1012, "Triangles through slicing, wrapping and folding",
        "Sections of a four-dimensional cube, equal-area polar cells, three independent tetrahedral hinges, and selective folds in a 162-triangle mesh.");
  text(out, 36, 126, "Diagonal slice of a 4-cube", "heading");
  text(out, 36, 153, "One color per coordinate axis.");
  text(out, 36, 175, "A moving plane changes which");
  text(out, 36, 196, "faces meet in the medallion.");
  constexpr std::array centers{421,674,926};
  constexpr std::array levels{.85,1.5,2.0};
  constexpr std::array sections{"Tetrahedron · 0.85", "Truncated tetrahedron · 1.5", "Octahedron · 2"};
  for (unsigned i = 0; i < centers.size(); ++i)
    {
      const auto card = i == 1 ? " data-card=\"cube-section\" data-view-box=\"599 102 151 150\" aria-label=\"Truncated tetrahedron at t = 1.5\"" : "";
      out << std::format("<g id=\"cube-section-{}\"{}>", i, card)
          << surface(triangle_studies::cube_section(levels[i]), {{double(centers[i]),182},87,{-.55,.48}}, subject::section).str()
          << "</g>\n";
      text(out, centers[i], 292, sections[i], "key");
    }
  out << "<path class=\"rule\" d=\"M34 314H1066\"/>\n";
  text(out, 36, 355, "Equal-area polar cells", "heading");
  text(out, 36, 382, "Split a rectangle diagonally.");
  text(out, 36, 404, "Wrap angle and squared radius");
  text(out, 36, 425, "around a common center.");
  constexpr std::array holes{.0,.30,.63};
  for (unsigned i = 0; i < centers.size(); ++i)
    {
      const auto card = i == 1 ? " data-card=\"polar-cells\" data-view-box=\"589 334 170 170\" aria-label=\"Annulus with inner radius 0.30\"" : "";
      out << std::format("<g id=\"polar-{}\"{} transform=\"translate({} 419) scale(77)\">\n", i, card, centers[i]);
      const auto cells = triangle_studies::polar_cells(12, 3, holes[i], 12);
      for (std::size_t j = 0; j < cells.size(); ++j)
        {
          const auto pigment = j % 2 ? teal : ochre;
          const auto shade = izzi::combine_color_qi(pigment, 1, paper, .18 * (j / 24));
          out << izzi::make_path(izzi::make_path_data_from_points(cells[j]) + "Z",
                                {shade,1,ink,1,.008}).str();
        }
      out << "</g>\n";
      text(out, centers[i], 528, std::format("Inner radius · {:g}", holes[i]), "key");
    }
  out << "<path class=\"rule\" d=\"M34 550H1066\"/>\n";
  text(out, 36, 592, "Hinged tetrahedral net", "heading");
  text(out, 36, 619, "Each ink follows one face.");
  text(out, 36, 641, "All three free tips meet");
  text(out, 36, 662, "at the same point in space.");
  constexpr std::array fold_centers{346,544,742,940};
  constexpr std::array<std::array<double,3>,4> fractions{{{0,0,0},{.75,0,0},{.4,.85,0},{1,1,1}}};
  constexpr std::array folds{"Flat net", "One wing raised", "Two unequal folds", "Closed · 109.5°"};
  for (unsigned i = 0; i < fold_centers.size(); ++i)
    {
      const auto card = i == 2 ? " data-card=\"folding-tetrahedron\" data-view-box=\"678 584 153 90\" aria-label=\"Two wings raised, one flat\"" : "";
      out << std::format("<g id=\"fold-{}\"{}>", i, card)
          << surface(triangle_studies::folding_tetrahedron(fractions[i]),
                     {{double(fold_centers[i]),640},47,{.16,-.20}}, subject::wings).str() << "</g>\n";
      text(out, fold_centers[i], 754, folds[i], "key");
    }
  out << "<path class=\"rule\" d=\"M34 778H1066\"/>\n";
  text(out, 36, 820, "Selective mesh folds", "heading");
  text(out, 36, 847, "A 9 × 9 sheet has 162 triangles.");
  text(out, 36, 869, "A crease lifts a whole patch.");
  text(out, 36, 891, "Color follows the panel normal.");
  constexpr double deg = std::numbers::pi/180;
  const std::array<std::vector<triangle_studies::crease>,3> creases{{
    {}, {{4,64*deg}}, {{4,75*deg},{7,-65*deg},{14,50*deg}}
  }};
  constexpr std::array mesh_labels{"Flat sheet", "Corner · 16 triangles lifted", "Three creases · center stays flat"};
  for (unsigned i = 0; i < centers.size(); ++i)
    {
      const auto card = i == 2 ? " data-card=\"folded-lattice\" data-view-box=\"837 812 181 138\" aria-label=\"Three creases in a 9 × 9 sheet\"" : "";
      out << std::format("<g id=\"folded-mesh-{}\"{}>", i, card)
          << surface(triangle_studies::folded_lattice(9, creases[i]),
                     {{double(centers[i]),881},13.6,{-.12,0}}, subject::lattice).str() << "</g>\n";
      text(out, centers[i], 980, mesh_labels[i], "key");
    }
  out << "</svg>\n";
}
} // namespace

int main(int argc, char** argv)
{
  if (argc != 3 || (std::string_view(argv[1]) != "archive" && std::string_view(argv[1]) != "coordinates"))
    {
      std::cerr << "usage: triangle-pattern-studies {archive|coordinates} output.svg\n";
      return 2;
    }
  std::ofstream out(argv[2]);
  if (std::string_view(argv[1]) == "archive") archive_plate(out);
  else coordinate_plate(out);
  out.close();
  if (!out) { std::cerr << "could not write " << argv[2] << '\n'; return 1; }
}
