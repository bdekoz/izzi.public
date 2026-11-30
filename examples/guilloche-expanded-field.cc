// Copyright (c) 2026 Benjamin De Kosnik. GPL-3.0-or-later.
// Render an editable scene or generate the comparison plate's native controls.
#include <izzi-svg-guilloche-json.h>
#include <izzi-svg-portrait.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>

namespace g=izzi::guilloche;
namespace p=izzi::portrait;
namespace fs=std::filesystem;

static void write(const fs::path& file,const std::string& text)
{
  std::ofstream out;
  out.exceptions(std::ios::failbit|std::ios::badbit);
  out.open(file); out<<text;
}

static void controls(const fs::path& dir)
{
  fs::create_directories(dir);
  const g::point center{80,80};
  const auto save=[&](const std::string& name,std::vector<g::composition_spec> forms) {
    g::scene_spec s;
    s.id=name; s.title=name; s.width=s.height=160; s.transparent_background=true;
    s.plates={{"base","#193B50",.55,1,g::blend_mode::source_over,{},0},
              {"accent","#A63150",.55,1,g::blend_mode::source_over,{},0}};
    for (std::size_t i=0;i<forms.size();++i) forms[i].id="control-"+std::to_string(i);
    if (name=="lobed-control") s.plates[0].stroke_width=.52;
    s.compositions=std::move(forms);
    write(dir/(name+".svg"),g::render_svg(s));
  };
  g::p2_barleycorn_tuning grain;
  grain.rows=21; grain.columns=17; grain.grain_width=1.25; grain.grain_height=1; grain.overlap=0;
  grain.relief=.6; grain.samples=18;
  save("barleycorn",{g::make_p2_barleycorn({0,0},8,grain)});
  g::hobnail_spec nails;
  nails.rows=nails.columns=16; nails.pitch=10; nails.contours=2; nails.samples=2;
  save("hobnail",{g::make_hobnail(center,nails)});
  g::basketweave_spec weave;
  weave.rows=weave.columns=16; weave.pitch=10; weave.band_width=6;
  weave.strands=4; weave.clearance=1; weave.samples=2;
  save("weave",{g::make_basketweave(center,weave)});
  g::contour_loop_spec loop;
  loop.radius=51; loop.cycles=24; loop.normal_amplitude=10; loop.tangent_amplitude=4;
  loop.samples=1536;
  g::composition_spec c; c.centerline={center,1,loop}; c.family.count=5; c.family.phase_step=.33;
  save("contour-loop",{c});
  g::polar_contour_spec lobed; lobed.radius=38; lobed.modes={{24,2.4/38,0}}; lobed.samples=768;
  save("lobed-control",{g::make_lobed_contour(center,lobed,12,1.3)});
  g::dutch_quad_tuning dutch;
  save("dutch-medallion",g::make_dutch_quad_medallion(center,65,0,1,0,1,dutch));
  g::p3_multicolor_line_tuning ramp;
  ramp.line_count=53; ramp.spacing_fraction=.016; ramp.curvature_fraction=.05;
  ramp.ramp={"#1D4866","#0D827B","#C65945","#872953"}; ramp.apply_blend=false;
  save("line-ramp",{g::make_p3_multicolor_line(center,160,ramp)});
  g::relief_ruling_spec flat;
  flat.surface=g::relief_surface::plane; flat.aperture=g::ruling_aperture::rectangle;
  flat.width=flat.height=160; flat.angle=14*g::pi/180; flat.pitch=3.4; flat.lateral_throw=0;
  save("flat-screen",{g::make_relief_ruling(center,flat)});
  g::composition_spec roulette;
  g::roulette_spec gear; gear.kind=g::roulette_kind::hypotrochoid; gear.fixed_radius=11;
  gear.rolling_radius=4; gear.point_distance=2; gear.samples_per_turn=160;
  roulette.centerline={center,7,gear};
  save("hypotrochoid",{roulette});

  // Illuminate the same z=(1-r²)² dome used by relief_ruling_spec, then send
  // its luminance and aperture through the normal portrait preparation API.
  const std::size_t n=96;
  std::vector<float> light(n*n,1),mask(n*n,0);
  for (std::size_t j=0;j<n;++j) for (std::size_t i=0;i<n;++i)
    {
      const double x=(2*i+1.)/n-1,y=(2*j+1.)/n-1,z=1-x*x-y*y;
      if (z<=0) continue;
      const double nx=4*x*z,ny=4*y*z;
      light[j*n+i]=std::clamp(.15+.80*std::max(0.,(-.50*nx-.50*ny+.7071)/std::hypot(nx,ny,1.)),0.,1.);
      mask[j*n+i]=1;
    }
  p::source_view source{"relief-control",{light,n,n,n},{mask,n,n,n},{},{}};
  p::prepare_spec prep; prep.crop={0,0,n,n}; prep.analysis_long_edge=n;
  auto recipe=p::currency_engraving_v1(); recipe.width_mm=100*25.4/72;
  recipe.hatches[0].width_mm=.14; recipe.stipple.diameter_mm=.19;
  p::svg_options options; options.id_prefix="tonal-dome"; options.units_per_mm=72/25.4;
  write(dir/"tonal-dome.svg",p::render_svg(p::resolve(p::prepare(source,prep),recipe),{},options));
}

int main(int argc,char** argv)
{
  try
    {
      if (argc==3 && std::string_view(argv[1])=="--controls")
        { controls(argv[2]); return 0; }
      if (argc!=3 && argc!=4)
        throw std::invalid_argument("usage: izzi_guilloche_expanded_field SCENE.json OUTPUT.svg [RESOLVED.json] or --controls DIRECTORY");
      std::ifstream in(argv[1]);
      if (!in) throw std::runtime_error("cannot open "+std::string(argv[1]));
      auto result=g::resolve_guilloche_scene_json(std::string(std::istreambuf_iterator<char>(in),{}));
      if (!result.ok())
        {
          for (const auto& d:result.diagnostics) std::cerr<<d.pointer<<" "<<d.observed<<" ("<<d.expected<<")\n";
          return 1;
        }
      write(argv[2],result.svg);
      if (argc==4) write(argv[3],result.json+"\n");
    }
  catch (const std::exception& e) { std::cerr<<e.what()<<'\n';return 1; }
}
