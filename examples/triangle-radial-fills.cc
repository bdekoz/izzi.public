// SPDX-License-Identifier: GPL-3.0-or-later
#include "izzi-svg-radial-fill-triangle.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <numbers>

namespace tf = izzi::triangle_fills;

namespace {
constexpr izzi::color_qi ink{35, 54, 61}, teal{43, 137, 134}, ochre{214, 154, 72};
constexpr izzi::color_qi coral{185, 82, 62}, paper{249, 246, 237};

izzi::group_element
flat_plan(const tf::drawing& faces, bool two_inks = false)
{
  return tf::render(faces, [=](izzi::path_element& path, const tf::projected_face& face) {
    const auto pen = two_inks && face.id == 1 ? coral : ink;
    path.add_style({izzi::color::none, 0, pen, 1, 1.15});
  });
}

izzi::group_element
relief_print(const tf::drawing& faces, izzi::color_qi pigment, bool two_inks = false)
{
  const auto light = izzi::polyhedra::unit({-0.55, 0.55, 0.7});
  return tf::render(faces, [&](izzi::path_element& path, const tf::projected_face& face) {
    const auto base = two_inks && face.id == 1 ? coral : pigment;
    const double facing = two_inks && face.normal[2] < 0 ? -1.0 : 1.0;
    const double diffuse = std::clamp(facing * izzi::polyhedra::dot(face.normal, light), -1.0, 1.0);
    const auto shade = izzi::combine_color_qi(ink, 0.65 - 0.35*diffuse, base, 1 + diffuse);
    const auto fill = izzi::combine_color_qi(shade, 1, paper, 0.38 * std::max(diffuse, 0.0));
    path.add_style({fill, 1, ink, 1, 0.85});
  });
}

void write_plate(std::ostream& out)
{
  out << R"svg(<svg xmlns="http://www.w3.org/2000/svg" width="1100" height="750" viewBox="0 0 1100 750" role="img" aria-labelledby="title desc">
<title id="title">Triangle forms in projection</title>
<desc id="desc">Each column follows one construction from a flat plan to a lifted surface. The bottom row applies a continuous radial wash, repeats a five-sided crown in a band, and shows the two sides of a crossing.</desc>
<defs>
  <radialGradient id="wash" gradientUnits="userSpaceOnUse" cx="275" cy="637" r="80">
    <stop stop-color="#f8ca80"/><stop offset=".48" stop-color="#da916b"/>
    <stop offset=".77" stop-color="#4d9992"/><stop offset="1" stop-color="#234953"/>
  </radialGradient>
  <pattern id="crown-band" patternUnits="userSpaceOnUse" x="493" y="609" width="48" height="54">
)svg";
  out << relief_print(tf::project(tf::polygon_crown{5, 0.48, 0.6},
                                  {{24, 27}, 22, {0.18, -0.3}}), ochre).str();
  out << R"svg(  </pattern>
</defs>
<rect width="1100" height="750" fill="#f9f6ed"/>
<g fill="#23363d" font-family="system-ui,sans-serif">
  <text x="34" y="55" font-family="Georgia,serif" font-size="38">Triangle forms in projection</text>
  <text x="1066" y="53" text-anchor="end" font-size="15">Fuller archive studies</text>
  <path d="M34 77H1066 M34 335H1066 M34 552H1066" stroke="#c2bbaa" fill="none"/>
  <g font-size="20" font-weight="600" text-anchor="middle">
    <text x="275" y="113">Triangular lattice</text>
    <text x="590" y="113">Polygon crown</text>
    <text x="905" y="113">Crossed sheets</text>
  </g>
  <g font-size="14" fill="#526369" text-anchor="middle">
    <text x="275" y="136">3 shells · 54 triangular cells</text>
    <text x="590" y="136">5 roof edges · 10 rim edges</text>
    <text x="905" y="136">2 triangles · 60° in-plane offset</text>
  </g>
  <g font-size="18" font-weight="600">
    <text x="34" y="239">Plan</text><text x="34" y="438">Relief</text><text x="34" y="634">Application</text>
  </g>
  <g font-size="13" fill="#526369">
    <text x="34" y="260">zero height</text><text x="34" y="459">oblique view</text>
  </g>
</g>
)svg";
  out << flat_plan(tf::project(tf::lattice_relief{3, 0, 1}, {{275, 240}, 83})).str()
      << flat_plan(tf::project(tf::polygon_crown{5, 0.55, 0}, {{590, 240}, 79})).str()
      << flat_plan(tf::project(tf::crossed_sheets{0}, {{905, 240}, 82}), true).str();

  const tf::camera oblique{0.25, -0.65};
  out << "<g data-card=\"lattice-relief\" data-view-box=\"158 353 234 189\" aria-label=\"Three lifted rings\">"
      << relief_print(tf::project(tf::lattice_relief{3, 0.63, 0.32},
                                  {{275, 447}, 111, oblique}), teal).str()
      << "</g>\n<g data-card=\"polygon-crown\" data-view-box=\"487 363 206 180\" aria-label=\"Pentagonal roof at height 0.68\">"
      << relief_print(tf::project(tf::polygon_crown{5, 0.55, 0.68},
                                  {{590, 453}, 102, oblique}), ochre).str()
      << "</g>\n<g data-card=\"crossed-sheets\" data-view-box=\"807 342 184 176\" aria-label=\"Two sheets at 0.54 radians of tilt\">"
      << relief_print(tf::project(tf::crossed_sheets{0.54},
                                  {{905, 448}, 99, oblique}), teal, true).str() << "</g>\n";

  // Every facet references the same user-space paint server.
  out << "<g stroke=\"#23363d\" stroke-width=\"0.6\">\n";
  out << tf::render(tf::project(tf::lattice_relief{3, 0, 1}, {{275, 637}, 80}),
                    [](izzi::path_element& path, const tf::projected_face&) {
                      path.add_fill("wash");
                    }).str() << "</g>\n";
  out << "<rect x=\"471\" y=\"609\" width=\"238\" height=\"54\" fill=\"url(#crown-band)\"/>\n";
  out << relief_print(tf::project(tf::crossed_sheets{}, {{850, 637}, 55}), teal, true).str()
      << relief_print(tf::project(tf::crossed_sheets{},
                                  {{960, 637}, 55, {0, std::numbers::pi}}), teal, true).str();
  out << R"svg(<g text-anchor="middle" fill="#23363d" font-family="system-ui,sans-serif" font-size="15">
  <text x="275" y="726">One radial gradient across the field</text>
  <text x="590" y="726">Spaced repeat along a band</text>
  <text x="905" y="726">Front and reverse of the same crossing</text>
</g>
</svg>
)svg";
}
} // namespace

int main(int argc, char** argv)
{
  if (argc > 2)
    {
      std::cerr << "usage: triangle-radial-fills [output.svg]\n";
      return 2;
    }
  const char* name = argc == 2 ? argv[1] : "triangle-radial-fills.svg";
  std::ofstream out(name);
  write_plate(out);
  out.close();
  if (!out)
    {
      std::cerr << "could not write " << name << '\n';
      return 1;
    }
}
