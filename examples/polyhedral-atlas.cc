// Render convex and crossing surfaces from the same C++ geometry used by the print atlas.
// SPDX-License-Identifier: GPL-3.0-or-later
#include "izzi-geometry.h"
#include "polyhedral-studies.h"
#include <fstream>
#include <iomanip>
#include <iostream>

namespace ph = izzi::polyhedra;

namespace {
struct study
{
  std::string title, note;
  ph::circuit_surface surface;
  ph::camera camera;
  ph::face_fill rule;
  double scale;
  std::optional<ph::edge> highlight = {};
};

constexpr std::array<izzi::color_qi,7> colors{{
  {125,205,186}, {247,180,98}, {148,185,216}, {214,223,232},
  {158,199,192}, {101,157,180}, {181,164,206}
}};

std::vector<study> studies()
{
  using enum ph::face_fill;
  const auto prism = ph::make_circuit_surface(ph::star_prism(5,2).boundary);
  return {
    {"Pentagram", "Even-odd", atlas::pentagram(), {0,0}, evenodd, 65},
    {"Pentagram", "Nonzero", atlas::pentagram(), {0,0}, nonzero, 65},
    {"Front view", "Edge 4-5 hidden from 1/4 to 1/2", atlas::sheets(), {0,0}, evenodd, 40, ph::edge{4,5}},
    {"Turned view", "Edge 4-5 hidden from 1/6 to 1/2", atlas::sheets(), {-std::atan(0.5),0}, evenodd, 55, ph::edge{4,5}},
    {"Hexagram", "Two loops, even-odd", atlas::hexagram(), {0,0}, evenodd, 61},
    {"Hexagram", "Two loops, nonzero", atlas::hexagram(), {0,0}, nonzero, 61},
    {"Star prism", "Even-odd", prism, {0.4,0.35}, evenodd, 65},
    {"Star prism", "Nonzero", prism, {0.4,0.35}, nonzero, 65}
  };
}

// A small, directly composable SVG example. The default invocation writes one SVG.
void sampler()
{
  const izzi::style ink{izzi::color::white, 0, izzi::color::black, 1, 1.5};
  const izzi::style wash{izzi::color::gray50, 0.45, izzi::color::black, 1, 1.5};
  izzi::svg_element page("polyhedral-atlas", {760, 616});
  const auto mode = ph::edge_mode::dashed_hidden;
  page.add_element(izzi::make_polyhedron({80, 110}, ink, 72, ph::solid_id::dodecahedron, "Dodecahedron", {}, mode));
  page.add_element(izzi::make_polyhedron({230, 110}, ink, 72, ph::solid_id::truncated_icosahedron, "Truncated icosahedron", {}, mode));
  page.add_element(izzi::make_polyhedron({380, 110}, ink, 72, ph::solid_id::rhombic_dodecahedron, "Rhombic dodecahedron", {}, mode));
  page.add_element(izzi::make_polyhedron({530, 110}, ink, 72, ph::johnson_mesh(92), "J92", {}, mode));
  page.add_element(izzi::make_star_face({680, 110}, wash, 65, ph::star_mesh(ph::star_id::small_stellated_dodecahedron)));
  const izzi::style solid{izzi::color::white, 1, {22,45,53}, 1, 1.35};
  unsigned i = 0;
  for (const auto& item : studies())
    {
      const unsigned x = 95 + (i%4)*190, y = 290 + (i/4)*202;
      page.add_element(izzi::make_opaque_polyhedron({x,y},solid,item.scale,item.surface,
                       item.title + " / " + item.note,item.camera,item.rule,colors));
      const auto caption = [&](double cx, double cy, unsigned size, const std::string& label) {
        page.add_raw("<text x=\"" + std::to_string(cx) + "\" y=\"" + std::to_string(cy)
                     + "\" text-anchor=\"middle\" font-family=\"sans-serif\" font-size=\""
                     + std::to_string(size) + "\" fill=\"#162d35\">" + izzi::escape_xml_text(label) + "</text>");
      };
      if (item.highlight)
        for (auto id : {item.highlight->first,item.highlight->second})
          {
            const auto p = ph::rotate(item.surface.vertices.at(id),item.camera);
            caption(x+item.scale*p[0],y-item.scale*p[1]+13,10,std::to_string(id));
          }
      caption(x,y+83,13,item.title);
      caption(x,y+101,10,item.note);
      ++i;
    }
}

template<class Range, class Emit>
void array(std::ostream& out, const Range& range, Emit emit)
{
  out << '[';
  bool first = true;
  for (const auto& value : range) {
    if (!first) out << ',';
    emit(value);
    first = false;
  }
  out << ']';
}

void coordinates(std::ostream& out, const auto& p)
{ array(out, p, [&](auto x){ out << x; }); }

using planar = std::vector<std::vector<ph::vec2>>;

planar flat_net(const ph::mesh& m, const ph::net_layout& layout)
{
  planar result;
  for (std::size_t i = 0; i < m.faces.size(); ++i) {
    auto& face = result.emplace_back();
    for (auto v : m.faces[i]) face.push_back(layout.faces[i].at(v));
  }
  return result;
}

void entry(std::ostream& out, std::string_view id, std::string_view name, std::string_view family,
           const ph::mesh& m, const planar& flat, std::string_view symbol = "",
           const std::vector<ph::hinge>& hinges = {})
{
  out << "{\"id\":" << std::quoted(id) << ",\"name\":" << std::quoted(name)
      << ",\"family\":" << std::quoted(family) << ",\"symbol\":" << std::quoted(symbol) << ",\"v\":";
  array(out, m.vertices, [&](const auto& v){ coordinates(out, v); });
  out << ",\"f\":";
  array(out, m.faces, [&](const auto& f){ coordinates(out, f); });
  out << ",\"e\":";
  array(out, m.edges, [&](const auto& e){ coordinates(out, std::array{e.first,e.second}); });
  out << ",\"hinges\":";
  array(out, hinges, [&](const auto& h){ coordinates(out, std::array{h.vertices.first,h.vertices.second}); });
  out << ",\"flat\":";
  array(out, flat, [&](const auto& face){
    array(out, face, [&](const auto& p){ coordinates(out, p); });
  });
  out << '}';
}

void export_atlas(std::ostream& out)
{
  out.imbue(std::locale::classic());
  out << std::setprecision(12) << '[';
  constexpr std::array families{"Platonic", "Archimedean", "Catalan", "Johnson"};
  bool first = true;
  for (const auto& s : ph::catalog()) {
    if (!first) out << ",\n";
    first = false;
    const auto m = ph::convex_mesh(s.id);
    const auto id = s.johnson_number ? "J" + std::to_string(s.johnson_number) : std::string(s.name);
    const auto layout = ph::unfold_with_hinges(m);
    entry(out, id, s.name, families.at(static_cast<unsigned>(s.family)), m, flat_net(m, layout), "", layout.hinges);
  }
  for (const auto& s : ph::star_catalog()) {
    const auto m = ph::star_mesh(s.id);
    out << ",\n";
    entry(out, s.name, s.name, "Kepler-Poinsot", m.boundary, {ph::face_diagram(m)}, s.schlafli);
  }
  for (unsigned n = 5; n <= 12; ++n)
    for (unsigned k = 2; k <= (n-1)/2; ++k) {
      if (std::gcd(n,k) != 1) continue;
      const auto m = ph::star_prism(n, k);
      const auto ratio = std::to_string(n) + "/" + std::to_string(k);
      out << ",\n";
      entry(out, "prism-" + std::to_string(n) + "-" + std::to_string(k), "Star prism",
            "Star prisms", m.boundary, {ph::face_diagram(m)}, "{" + ratio + "}");
    }
  out << "]\n";
}

// The print publisher consumes the same tagged projections as the SVG adapter.
void export_studies(std::ostream& out)
{
  out.imbue(std::locale::classic());
  out << std::setprecision(17) << "{\"colors\":";
  array(out, colors, [&](auto c){ coordinates(out,std::array{c.r,c.g,c.b}); });
  out << ",\"views\":";
  array(out, studies(), [&](const auto& item){
    const auto view = ph::project_circuits(item.surface,item.camera,item.rule);
    out << "{\"title\":" << std::quoted(item.title) << ",\"note\":" << std::quoted(item.note);
    if (item.highlight)
      out << ",\"highlight\":[" << item.highlight->first << ',' << item.highlight->second << ']';
    out << ",\"vertices\":";
    array(out, view.vertices, [&](auto p){ coordinates(out,p); });
    out << ",\"triangles\":";
    array(out, view.triangles, [&](const auto& t){
      out << '[' << t.face << ',';
      array(out,t.points,[&](auto p){ coordinates(out,p); });
      out << ']';
    });
    out << ",\"intervals\":";
    array(out,view.intervals,[&](const auto& run){
      out << '[' << run.source.first << ',' << run.source.second << ',' << run.begin
          << ',' << run.end << ',' << std::boolalpha << run.visible << ']';
    });
    out << '}';
  });
  const auto [m,tree] = atlas::prism(32);
  const auto layout = ph::unfold_with_hinges(m,tree);
  out << ",\"net\":";
  entry(out,"prism-32","32-sided prism","Prisms",m,flat_net(m,layout),"",layout.hinges);
  out << "}\n";
}
} // namespace

int main(int argc, char** argv)
{
  if (argc == 1) { sampler(); return 0; }
  const std::string_view option(argv[1]);
  if (argc != 3 || (option != "--data" && option != "--studies")) {
    std::cerr << "usage: polyhedral-atlas [--data FILE | --studies FILE]\n"; return 2;
  }
  std::ofstream out;
  out.exceptions(std::ios::badbit | std::ios::failbit);
  out.open(argv[2]);
  if (option == "--studies") export_studies(out);
  else export_atlas(out);
}
