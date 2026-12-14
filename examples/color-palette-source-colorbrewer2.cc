#include "izzi-svg.h"

void
test_color(std::string ofile, auto spectrum)
{
  using namespace std;
  using namespace izzi;

  const area<> a = izzi::k::square8bis_096;
  svg_element obj(ofile, a);

  svg_element emb = display_color_qis(spectrum, a, k::default_typo);
  obj.add_element(emb);
}


int main()
{
  test_color("color-palette-source-colorbrewer2-3", izzi::colorbrewer2s3s_palette);
  test_color("color-palette-source-colorbrewer2-9", izzi::colorbrewer2s9s_palette);
  return 0;
}
