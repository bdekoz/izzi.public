#include "izzi-svg-radial-swarm-metadata.h"

#include <filesystem>
#include <iostream>
#include <string>

namespace {

void
add_panel(izzi::svg_element& obj,
	  const izzi::swarm_metadata_cast_breakdown& data,
	  const izzi::point_2t origin)
{
  const auto x = std::get<0>(origin);
  izzi::typography label = izzi::k::hyperl_typo;
  label._M_style = {
    izzi::color::white, 1.0, izzi::color::white, 0.0, 0.0
  };
  label._M_anchor = izzi::typography::anchor::middle;
  label._M_align = izzi::typography::align::center;
  label._M_w = izzi::typography::weight::bold;
  izzi::sized_text(obj, label, 36, data.collection_key, x, 250);
  label._M_w = izzi::typography::weight::normal;
  izzi::sized_text(
    obj, label, 22,
    std::to_string(data.principal_lead_count) + " principal leads / "
    + std::to_string(data.leads_with_confirmed_ethnicity)
    + " with confirmed ethnicity assertions",
    x, 296);

  const izzi::id_value_umap values = izzi::swarm_metadata_kusama_values(
    data.ethnicity_counts);
  izzi::draw_swarm_metadata_kusama(
    obj, origin, values, 80, 20, true, 16);
}

} // namespace

int
main(int argc, char* argv[])
{
  if (argc != 2)
    {
      std::cerr << "usage: visualization-radial-kusama-swarm-ethnicities "
		<< "<alpha60-swarm-metadata-root>\n";
      return 1;
    }

  const std::filesystem::path repository(argv[1]);
  const auto ironheart = izzi::load_swarm_metadata_cast_breakdown(
    repository, "ironheart-01");
  const auto altered_carbon = izzi::load_swarm_metadata_cast_breakdown(
    repository, "altered-carbon-02");

  constexpr izzi::area<> viewport = izzi::k::v4k_h;
  izzi::svg_element obj("radial-kusama-swarm-ethnicities", viewport);
  obj.add_desc("Side-by-side full principal-cast ethnicity assertions for "
	       "ironheart-01 and altered-carbon-02. Missing confirmed assertions "
	       "remain visible instead of being inferred.");
  izzi::add_atkinson_hyperlegible_font(obj);
  const izzi::style background = {
    izzi::color::wcag_dgray, 1.0, izzi::color::wcag_dgray, 0.0, 0.0
  };
  obj.add_element(izzi::make_rect({ 0, 0 }, background,
				 { viewport._M_width, viewport._M_height }));

  izzi::typography title = izzi::k::hyperl_typo;
  title._M_style = {
    izzi::color::white, 1.0, izzi::color::white, 0.0, 0.0
  };
  title._M_anchor = izzi::typography::anchor::start;
  title._M_align = izzi::typography::align::left;
  title._M_w = izzi::typography::weight::bold;
  izzi::sized_text(obj, title, 44, "full principal-cast ethnicity breakdown",
		  80, 96);
  title._M_w = izzi::typography::weight::normal;
  izzi::sized_text(
    obj, title, 24,
    "confirmed person-review tags; multiple tags may apply to one lead; "
    "absence remains explicit",
    80, 148);

  add_panel(obj, ironheart, { 960, 1240 });
  add_panel(obj, altered_carbon, { 2880, 1240 });
  std::cout << "rendered " << ironheart.principal_lead_count
	    << " ironheart-01 and " << altered_carbon.principal_lead_count
	    << " altered-carbon-02 principal leads\n";
  return 0;
}
