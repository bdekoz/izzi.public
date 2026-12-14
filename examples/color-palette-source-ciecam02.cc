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
  auto spectrum = izzi::ciecam02_palette;
  test_color("color-palette-source-ciecam02", spectrum);

  auto spectrums(spectrum);
  std::sort(spectrums.begin(), spectrums.end(), izzi::color_qf_lt);
  std::reverse(spectrums.begin(), spectrums.end());
  test_color("color-palette-source-ciecam02-sorted", spectrums);
  return 0;
}
