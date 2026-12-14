// Draw the same marks on an opaque, reversed and translucent ground.
#include <izzi-svg.h>

int
main()
{
  using namespace izzi;
  svg_element page("color-dyads", {1080, 342});
  constexpr auto original = *find_randoma11y_dyad(color::asamablue);
  constexpr color_dyad reversed{original.foreground, original.background};
  const style paper{color::white, 1, color::white, 0, 0};
  page.add_element(make_rect({0, 0}, paper, {1080, 342}));

  auto panel = [&](int x, color_dyad pair, double opacity, const char* caption) {
    const auto [ground, ink] = pair;
    const style field{ground, opacity, ground, 0, 0};
    const style line{ground, 0, ink, 1, 6};
    page.add_element(make_rect({x, 0}, field, {360, 342}));
    for (int i = 0; i < 9; ++i)
      page.add_element(make_circle({x + 180, 132 + 4 * i}, line, 105 - 11 * i));

    auto label = k::default_typo;
    label._M_anchor = typography::anchor::middle;
    label._M_align = typography::align::center;
    label._M_style = {ink, 1, ink, 0, 0};
    sized_text(page, label, 24, caption, x + 180, 299);
  };

  panel(0, original, 1, "Original");
  panel(360, reversed, 1, "Reversed");
  panel(720, original, 0.5, "50% over white");
}
