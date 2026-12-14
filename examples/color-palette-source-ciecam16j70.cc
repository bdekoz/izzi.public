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
  auto spectrum = izzi::ciecam16j70_palette;
  test_color("color-palette-source-ciecam16j70", spectrum);

  auto spectrums(spectrum);

  test_color("color-palette-source-ciecam16j70-sorted", spectrums);
  return 0;
}
