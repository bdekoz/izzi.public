#include "izzi-svg.h"

void
test_color(std::string ofile)
{
  using namespace std;
  using namespace izzi;

  area<> a = izzi::k::square8bis_096;
  svg_element obj(ofile, a);

  typography typo = k::default_typo;
  typo._M_style = k::w_style;
  typo._M_size = 24;
  typo._M_align = typography::align::left;
  typo._M_anchor = typography::anchor::start;

  const uint wcag_n = 3;
  using bw_array = std::array<color, wcag_n>;

  bw_array spectrum =
    {
      color::wcag_lgray, color::wcag_gray, color::wcag_dgray
    };

  svg_element emb = display_color_qis(spectrum, a, k::default_typo);
  obj.add_element(emb);
}


int main()
{
  test_color("color-palette-4");
  return 0;
}
