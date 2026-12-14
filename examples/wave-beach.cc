// SPDX-License-Identifier: GPL-3.0-or-later
// Render the eight independently magnified shoreline patches on one SVG plate.
#include <izzi-wave.h>
#include <fstream>
#include <iostream>

int main(int argc, char** argv)
{
  if (argc > 2)
    {
      std::cerr << "Usage: izzi_wave_beach_plate [output.svg]\n";
      return 2;
    }
  std::ofstream out(argc == 2 ? argv[1] : "wave-beach.svg");
  if (!out) return 1;
  namespace beach = izzi::wave::beach;
  const beach::config settings;
  out << R"(<svg xmlns="http://www.w3.org/2000/svg" width="1040" height="548" viewBox="0 0 1040 548" role="img" aria-labelledby="title description">
<title id="title">Minor beach features</title>
<desc id="description">Eight plan views drawn at independent scales. The sea lies toward the bottom of every panel.</desc>
<rect width="1040" height="548" fill="#faf7ed"/>
<g font-family="Source Sans 3, sans-serif" fill="#213d41">
<text x="24" y="44" font-size="32" font-weight="600">Minor beach features</text>
<text x="24" y="74" font-size="16">Quartz sand · 0.35 mm median grain · relative force 0.55 · 60 s exposure</text>
)";
  for (std::size_t i = 0; i < beach::features.size(); ++i)
    {
      const auto f = beach::features[i];
      const double x = 24 + 252 * (i % 4), y = 96 + 208 * (i / 4);
      out << "<g id=\"" << f.id << "\"><title>" << f.title << "</title>\n"
          << "<rect x=\"" << x << "\" y=\"" << y
          << "\" width=\"236\" height=\"191\" rx=\"3\" fill=\"#f1ead9\"/>\n"
          << "<text x=\"" << x + 12 << "\" y=\"" << y + 28
          << "\" font-size=\"19\" font-weight=\"600\">" << f.title << "</text>\n"
          << "<path stroke=\"#20575a\" stroke-width=\"1.4\" stroke-linecap=\"round\" "
          << "stroke-linejoin=\"round\" fill=\""
          << (f.kind == beach::feature::pinholes ? "#516862" : "none") << "\" d=\""
          << beach::make_path(f.kind, {x + 9, y + 35, x + 227, y + 180}, settings)
          << "\"/>\n</g>\n";
    }
  out << "<text x=\"24\" y=\"527\" font-size=\"15\">Plan view · seaward is down · each feature is magnified independently</text>\n</g></svg>\n";
  out.close();
  return out ? 0 : 1;
}
