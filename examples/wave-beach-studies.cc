// SPDX-License-Identifier: GPL-3.0-or-later
// Write one editable parameter sheet per form. Every cell uses the same box.
#include <izzi-wave.h>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace beach = izzi::wave::beach;
namespace fs = std::filesystem;

namespace {
constexpr int first_column = 116, pitch = 220;
constexpr std::array grain_values{0.08, 0.35, 4.0};
constexpr std::array force_values{0.15, 0.55, 0.95};

void label(std::ostream& out, int x, int y, int size, std::string_view value)
{
  out << "<text x=\"" << x << "\" y=\"" << y << "\" font-size=\"" << size << "\">"
      << value << "</text>\n";
}

void cell(std::ostream& out, const std::string& id, int x, int y, beach::feature kind,
          const beach::config& s, bool baseline)
{
  // Local coordinates keep path data directly comparable across cells.
  out << "<svg id=\"" << id << "\" x=\"" << x << "\" y=\"" << y
      << "\" width=\"210\" height=\"96\" viewBox=\"0 0 210 96\" overflow=\"hidden\""
      << " data-grain-mm=\"" << s.grain_mm << "\" data-material=\"" << int(s.material)
      << "\" data-force=\"" << s.force << "\" data-direction-rad=\"" << s.direction_rad
      << "\" data-duration-s=\"" << s.duration_s << "\" data-slope=\"" << s.slope
      << "\" data-seed=\"" << s.seed << "\">\n"
      << "<rect x=\"1\" y=\"1\" width=\"208\" height=\"94\" rx=\"3\" fill=\"#f1ead9\" stroke=\""
      << (baseline ? "#547b79" : "none") << "\"/>\n"
      << "<path fill=\"" << (kind == beach::feature::pinholes ? "#516862" : "none")
      << "\" stroke=\"#20575a\" stroke-width=\"1.15\" stroke-linejoin=\"round\" "
      << "stroke-linecap=\"round\" d=\"" << beach::make_path(kind, {28, 16, 182, 80}, s)
      << "\"/>\n</svg>\n";
}

template<class Set>
void strip(std::ostream& out, int& y, beach::feature kind, std::string_view id,
           std::string_view title, const std::array<std::string_view, 3>& labels, Set set)
{
  label(out, 18, y + 20, 17, title);
  for (int col = 0; col < 3; ++col)
    {
      beach::config settings;
      set(settings, col);
      const int x = first_column + col * pitch;
      label(out, x + 6, y + 20, 15, labels[col]);
      cell(out, std::string(id) + "-" + std::to_string(col), x, y + 29,
           kind, settings, col == 1);
    }
  y += 139;
}

void write_study(const fs::path& directory, const beach::feature_entry& f)
{
  using enum beach::feature;
  const bool slope_affects_form = f.kind == cusps || f.kind == rills || f.kind == steps
                                   || f.kind == swash_marks || f.kind == backwash_marks;
  const int height = 508 + (slope_affects_form ? 5 : 4) * 139;
  std::ofstream out;
  out.exceptions(std::ios::failbit | std::ios::badbit);
  out.open(directory / (std::string(f.id) + ".svg"));
  out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"790\" height=\"" << height
      << "\" viewBox=\"0 0 790 " << height << "\" role=\"img\" aria-labelledby=\"title desc\">\n"
      << "<title id=\"title\">" << f.title << " parameter study</title>\n"
      << "<desc id=\"desc\">Grain by wave force, then controlled comparisons. "
      << "Each outlined cell repeats the same baseline patch.</desc>\n"
      << "<rect width=\"790\" height=\"" << height << "\" fill=\"#faf7ed\"/>\n"
      << "<g font-family=\"Source Sans 3, sans-serif\" fill=\"#213d41\">\n";
  label(out, 18, 37, 29, std::string(f.title) + " · parameter study");
  label(out, 18, 65, 15, "Outlined cells share one baseline. Seaward is down at 0°.");
  label(out, 18, 91, 14, "Quartz · D50 0.35 mm · force 0.55 · 0° · 60 s · slope 0.10 · seed 1");
  label(out, 18, 128, 19, "Median grain diameter × relative wave force");
  constexpr std::array grain_labels{"0.08 mm", "0.35 mm", "4 mm"};
  constexpr std::array force_labels{"0.15", "0.55", "0.95"};
  label(out, 18, 157, 15, "Force");
  for (int col = 0; col < 3; ++col)
    label(out, first_column + col * pitch + 6, 157, 15, grain_labels[col]);
  for (int row = 0; row < 3; ++row)
    {
      label(out, 18, 216 + row * 104, 16, force_labels[row]);
      for (int col = 0; col < 3; ++col)
        {
          beach::config s;
          s.grain_mm = grain_values[col];
          s.force = force_values[row];
          cell(out, "grain-force-" + std::to_string(row) + "-" + std::to_string(col),
               first_column + col * pitch, 168 + row * 104, f.kind, s, row == 1 && col == 1);
        }
    }
  int y = 491;
  strip(out, y, f.kind, "material", "Material", {"Shell hash", "Quartz", "Volcanic grains"},
        [](auto& s, int i) {
          constexpr std::array choices{beach::sediment::shell_hash, beach::sediment::quartz,
                                       beach::sediment::volcanic};
          s.material = choices[i];
        });
  strip(out, y, f.kind, "direction", "Direction", {"−30°", "0°", "+30°"},
        [](auto& s, int i) { s.direction_rad = (i - 1) * std::numbers::pi / 6; });
  strip(out, y, f.kind, "duration", "Exposure", {"12 s", "60 s", "180 s"},
        [](auto& s, int i) { s.duration_s = std::array{12., 60., 180.}[i]; });
  if (slope_affects_form)
    strip(out, y, f.kind, "slope", "Rise/run", {"0.03", "0.10", "0.35"},
          [](auto& s, int i) { s.slope = std::array{0.03, 0.10, 0.35}[i]; });
  strip(out, y, f.kind, "seed", "Seed", {"7", "1", "29"},
        [](auto& s, int i) { s.seed = std::array{7u, 1u, 29u}[i]; });
  out << "</g></svg>\n";
  out.close();
}
} // namespace

int main(int argc, char** argv)
{
  if (argc > 2) { std::cerr << "Usage: izzi_wave_beach_studies [output-directory]\n"; return 2; }
  try
    {
      const fs::path directory(argc == 2 ? argv[1] : "wave-beach-studies");
      fs::create_directories(directory);
      for (const auto& f : beach::features) write_study(directory, f);
    }
  catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
