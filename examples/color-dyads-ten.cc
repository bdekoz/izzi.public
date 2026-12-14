// Draw ten high-contrast foregrounds on Asama blue, saved match first.
#include <izzi-svg.h>
#include <cstddef>
#include <cstdio>

int
main()
{
  using namespace izzi;
  constexpr color_qi ground = color::asamablue;
  constexpr std::size_t n = 10;
  const auto inks = make_randoma11y_pairs(ground, n);
  svg_element page("color-dyads-ten", {1080, 420});
  page.add_element(make_rect({0, 0}, {ground, 1, ground, 0, 0}, {1080, 420}));
  auto label = k::default_typo;
  label._M_anchor = typography::anchor::middle;
  label._M_align = typography::align::center;
  for (std::size_t i = 0; i < inks.size(); ++i)
    {
      const auto ink = inks[i];
      if (ink == color::none)
        break;
      const int x = 108 + 216 * int(i % 5);
      const int y = 90 + 210 * int(i / 5);
      page.add_element(make_circle({x, y}, {ink, 1, ink, 0, 0}, 68));
      label._M_style = {ground, 1, ground, 0, 0};
      // Offset the leading space in izzi text elements at each type size.
      sized_text(page, label, 56, "Aa", x - 9, y + 24);
      char hex[8];
      std::snprintf(hex, sizeof hex, "#%02hhX%02hhX%02hhX",
                    unsigned(ink.r), unsigned(ink.g), unsigned(ink.b));
      label._M_style = {ink, 1, ink, 0, 0};
      sized_text(page, label, 26, hex, x - 4, y + 104);
    }
}
