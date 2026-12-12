// SPDX-License-Identifier: GPL-3.0-or-later
// Render the public periodic and bounded builders in the same drawing.
#include <izzi-svg-guilloche.h>
#include <izzi-tiling.h>
#include <fstream>
#include <iostream>

namespace g = izzi::guilloche;
namespace t = izzi::tiling;

int main(int argc, char** argv)
{
  if (argc!=2) {
    std::cerr<<"Usage: izzi_islamic_geometry_patches output.svg\n";
    return 2;
  }
  g::scene_spec sheet;
  sheet.id="tiling-studies";
  sheet.title="Five geometric constructions in Izzi";
  sheet.description="Grille repeats, mosaic regions, two scales of girih ink and two pairs of translated multigrid windows.";
  sheet.width=960; sheet.height=960;
  sheet.background_color="#FAF6EC";
  sheet.plates={{"ink","#21353A",1.25},{"mineral","#176B68",1.3}};
  const auto place=[&](g::composition_spec composition,std::size_t plate=0) {
    composition.id+="-"+std::to_string(sheet.compositions.size());
    composition.plate_index=plate;
    sheet.compositions.push_back(std::move(composition));
  };
  for (unsigned col=0;col<3;++col) {
    const double x=160+320*col;
    g::arabesque_spec grille;
    grille.recipe=g::arabesque_recipe::semicircle_grille;
    grille.rows=col==0 ? 1 : col==1 ? 2 : 3;
    grille.columns=col==2 ? 5 : grille.rows;
    grille.pitch=col==0 ? 96 : col==1 ? 52 : 34;
    grille.rectangular_wrap=col==1;
    grille.samples=30;
    place(g::make_arabesque({x,130},grille));

    g::arabesque_spec mosaic;
    mosaic.recipe=g::arabesque_recipe::rosette16;
    mosaic.rows=mosaic.columns=col==2 ? 3 : 1;
    mosaic.pitch=col==2 ? 60 : 124;
    mosaic.fill=col!=0;
    mosaic.construction=col==0;
    place(g::make_arabesque({x-mosaic.pitch*.25,324},mosaic));

    const auto mode=col==0 ? t::ink_mode::construction : col==1 ? t::ink_mode::fine : t::ink_mode::combined;
    t::girih_bowtie_spec girih;
    girih.pitch=8.4;
    girih.window={-48,-80,48,80};
    girih.ink=mode;
    place(g::make_tiling_patch({x,518},girih));

    for (bool eightfold : {false,true}) {
      t::patch_spec spec=eightfold ? t::patch_spec{t::ammann_beenker_spec{}} : t::patch_spec{t::penrose_p3_spec{}};
      // The second panel moves the world window by one fine edge along x.
      // Move its page origin back by the same amount to register the viewport.
      const double pitch=26, shift=col==0 ? 0 : pitch;
      std::visit([&](auto& form) {
        form.pitch=pitch;
        form.window={-4*pitch+shift,-2.2*pitch,4*pitch+shift,2.2*pitch};
        form.ink=col==2 ? t::ink_mode::fine : t::ink_mode::construction;
      },spec);
      place(g::make_tiling_patch({x-shift,eightfold ? 887. : 708.},spec),eightfold);
    }
  }
  auto resolved=g::resolve(sheet);
  for (auto& mark : resolved.paths) {
    if (mark.id.find("-girih-parent-port-")!=std::string::npos) {
      mark.stroke_width=2.5;
      mark.stroke_color="#A44C35";
    }
    if (mark.shape==g::resolved_shape_kind::filled_polygon) {
      if (mark.id.ends_with("-center")) mark.fill_color="#176B68";
      else if (mark.id.find("-satellite-")!=std::string::npos) mark.fill_color="#BA8434";
    }
  }
  auto svg=g::render_svg(resolved);
  std::string labels;
  const auto label=[&](unsigned x,unsigned y,unsigned size,const char* text) {
    labels+="<text x=\""+std::to_string(x)+"\" y=\""+std::to_string(y)+"\" fill=\"#21353A\" "
            "font-family=\"sans-serif\" font-size=\""+std::to_string(size)+"\">"+text+"</text>\n";
  };
  constexpr std::array row_title{"Córdoba semicircle grille","Marrakech rosette","One-level girih bow tie",
                                 "Penrose P3","Ammann–Beenker"};
  constexpr const char* columns[][3]={{"One cell","Two-by-two repeat","Five-by-three crop"},
    {"Sector guides and outlines","Sixteen petals and satellite","Staggered field"},
    {"Visible tile edges","Fine midpoint ink","Parent and child ink"},
    {"Original window","Window shifted one edge","Midpoint ink in shifted window"},
    {"Original window","Window shifted one edge","Midpoint ink in shifted window"}};
  constexpr std::array<unsigned,5> tops{27,221,415,609,788};
  for (unsigned row=0;row<5;++row) {
    label(25,tops[row],22,row_title[row]);
    for (unsigned col=0;col<3;++col) label(25+col*320,tops[row]+25,15,columns[row][col]);
  }
  svg.insert(svg.rfind("</svg>"),labels);
  std::ofstream file(argv[1]);
  file<<svg;
  file.close();
  if (!file) {std::cerr<<"Could not write "<<argv[1]<<'\n'; return 1;}

  const auto mesh=izzi::polyhedra::convex_mesh("icosahedron");
  const auto net=izzi::polyhedra::unfold_with_hinges(mesh);
  const auto e=izzi::polyhedra::sub(mesh.vertices[mesh.faces[0][1]],mesh.vertices[mesh.faces[0][0]]);
  t::penrose_p3_spec field;
  field.pitch=std::hypot(e[0],e[1],e[2])/4.3;
  field.window=t::bounds(net);
  const auto folded=t::clip_to_net(t::make_patch(field),mesh,net);
  const auto hinges=std::count_if(folded.edges.begin(),folded.edges.end(),[](const auto& side){return side.hinge && side.matches;});
  std::cout<<argv[1]<<"\n"<<folded.fragments.size()<<" fragments on the unrotated net, "<<hinges<<" matching hinges\n";
}
