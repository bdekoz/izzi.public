// SPDX-License-Identifier: GPL-3.0-or-later
// Model-space records consumed by the offline triangle book.
#include "triangle-coordinate-studies.h"
#include "triangle-face-intersections.h"
#include "izzi-svg-polyhedral.h"
#include <iostream>
#include <iomanip>
#include <ranges>

namespace ph = izzi::polyhedra;
namespace tf = izzi::triangle_fills;
namespace ts = triangle_studies;
namespace ix = triangle_studies::intersections;

namespace {
// The stream contains numeric ranges, tuples and their textual record keys.
template<class T> void json(const T& v)
{
  if constexpr (std::is_arithmetic_v<T>) std::cout << v;
  else if constexpr (std::is_convertible_v<T,std::string_view>) std::cout << std::quoted(std::string(v));
  else
    {
      std::cout << '[';
      bool first=true;
      const auto element=[&](const auto& x) {
        if (!first) std::cout << ',';
        first=false;
        json(x);
      };
      if constexpr (std::ranges::range<T>) { for (const auto& x:v) element(x); }
      else std::apply([&](const auto&... xs){ (element(xs),...); },v);
      std::cout << ']';
    }
}
template<class T> void record(std::string key, const T& value)
{ json(std::tie(key,value)); std::cout << '\n'; }

using turns = std::vector<std::pair<int,int>>;
constexpr double degree=std::numbers::pi/180;
const std::vector<std::pair<std::string,turns>> presets{
  {"flat",{}},{"corner",{{4,64}}},{"pleat",{{4,75},{7,-65},{14,50}}},
  {"ridge",{{2,25},{4,-50},{6,25}}},{"fin",{{5,68},{6,-136},{7,68}}},
  {"multi-fin",{{3,65},{4,-130},{5,65},{7,65},{8,-130},{9,65},{13,65},{14,-130},{15,65}}},
  {"step",{{11,40},{13,-40}}},{"staircase",{{3,38},{5,-38},{7,38},{9,-38},{13,38},{15,-38}}},
  {"center-pyramid",{}},{"wave",{{1,32},{3,-32},{4,-32},{6,32},{7,32},{9,-32},
                                  {10,-32},{12,32},{13,32},{15,-32},{16,-32}}},
  {"stripe",{{3,45},{4,-45},{6,-45},{7,45},{12,45},{13,-45},{15,-45},{16,45}}},
  {"valley",{{2,-25},{4,50},{6,-25}}}};

void folds()
{
  for (const auto& [name,angles]:presets)
    {
      std::vector<ts::crease> creases;
      for (auto [k,angle]:angles) creases.push_back({k,angle*degree});
      const bool pyramid=name=="center-pyramid";
      const auto m=pyramid ? ts::center_pyramid(9) : ts::folded_mesh(9,creases);
      const double r=4/std::numbers::sqrt2;
      auto profile=pyramid ? std::vector<ph::vec2>{{-r,-r},{0,0},{r,-r}} : ts::fold_section(9,creases);
      record("fold:"+name,std::tie(m.vertices,m.faces,profile,angles));
    }
  record("small-faces",ts::folded_mesh(3,{}).faces);
  for (int code=0;code<243;++code)
    {
      std::string key(5,'0'); std::vector<ts::crease> creases;
      int digits=code;
      for (int i=4;i>=0;--i,digits/=3)
        {
          int trit=digits%3;
          key[i]="-0+"[trit];
          if (trit!=1) creases.push_back({i+1,(trit-1)*25*degree});
        }
      record("small:"+key,ts::folded_mesh(3,creases).vertices);
    }
}

ph::net_layout star_net(const ph::mesh& m)
{
  // Root edges in cyclic order. In every first child turn to side 3,
  // counting the incoming side as 0. The long arm then turns to side 2.
  std::vector<ph::hinge> hinges;
  const auto cross_to=[&](std::size_t parent, std::size_t index) {
    const auto& f=m.faces.at(parent);
    const auto a=f[index], b=f[(index+1)%5];
    for (std::size_t child=0;child<m.faces.size();++child)
      if (child!=parent)
        for (std::size_t j=0;j<5;++j)
          if (m.faces[child][j]==b && m.faces[child][(j+1)%5]==a)
            {
              hinges.push_back({parent,child,{a,b}});
              return std::pair{child,j};
            }
    throw std::logic_error("missing dodecahedral neighbor");
  };
  for (unsigned arm=0;arm<5;++arm)
    {
      const auto [first,j]=cross_to(0,arm);
      const auto [second,k]=cross_to(first,(j+3)%5);
      if (arm==0) cross_to(second,(k+2)%5);
    }
  return ph::unfold_with_hinges(m,hinges);
}
void net(std::string name, const ph::mesh& m, const ph::net_layout& layout)
{
  std::vector<std::vector<ph::vec2>> faces;
  for (std::size_t i=0;i<m.faces.size();++i)
    {
      auto& polygon=faces.emplace_back();
      for (auto id:m.faces[i]) polygon.push_back(layout.faces[i].at(id));
    }
  std::vector<std::array<std::size_t,4>> hinges;
  for (const auto& h:layout.hinges) hinges.push_back({h.parent,h.child,h.vertices.first,h.vertices.second});
  record("net:"+name,std::tie(faces,hinges));
}

void contacts(std::string name, const ph::mesh& m, unsigned other_size)
{
  using id=std::size_t;
  std::vector<id> ids;
  for (id i=0;i<m.faces.size() && ids.empty();++i)
    if (m.faces[i].size()==3)
      for (id j=0;j<m.faces.size();++j)
        if (j!=i && m.faces[j].size()==other_size)
          {
            std::vector<id> common;
            for (auto v:m.faces[i]) if (std::ranges::find(m.faces[j],v)!=m.faces[j].end()) common.push_back(v);
            if (common.size()!=(other_size==3 ? 1u : 2u)) continue;
            ids={i,j};
            if (other_size==3)
              for (id k=0;k<m.faces.size();++k)
                if (m.faces[k].size()==4 && std::ranges::find(m.faces[k],common[0])!=m.faces[k].end())
                  { ids.push_back(k); break; }
            break;
          }
  if (ids.size()<2) throw std::logic_error("missing study face pair");
  for (int c=0;c<=(other_size==3?3:0);++c)
    for (int a=1;a<=3;++a)
      for (int b=1;b<=3;++b)
        {
          const std::array scales{a,b,c};
          std::vector<ix::polygon> faces;
          std::vector<std::tuple<id,id,int,ix::polygon>> cuts;
          const std::vector<id> selected(ids.begin(),ids.begin()+(c?3:2));
          for (id i=0;i<selected.size();++i)
            {
              faces.push_back(ix::scaled_face(m,selected[i],scales[i]));
              for (id j=0;j<i;++j)
                {
                  auto hit=ix::intersect(selected[j],faces[j],selected[i],faces[i]);
                  cuts.emplace_back(hit.first,hit.second,static_cast<int>(hit.type),std::move(hit.points));
                }
            }
          record("contact:"+name+std::to_string(a)+std::to_string(b)+std::to_string(c),
                 std::tie(selected,faces,cuts));
        }
}

void planes()
{
  for (const std::string name:{"tetrahedron","octahedron","icosahedron","cube","dodecahedron",
                               "cuboctahedron","truncated-tetrahedron","icosidodecahedron"})
    {
      const auto m=ph::convex_mesh(name);
      record("solid:"+name,std::tie(m.vertices,m.faces));
      if (name=="dodecahedron") net(name,m,star_net(m));
      if (name=="icosahedron")
        {
          net(name,m,ph::unfold_with_hinges(m));
          for (int i=0;i<2;++i)
            {
              tf::placement at{{0,0},1,{.26+i*.63,-.23}};
              std::vector<std::pair<ph::edge,izzi::vrange>> paths;
              for (auto& arc:tf::spherical_edge_paths(m,24,at)) paths.emplace_back(arc.vertices,std::move(arc.points));
              record("sphere:"+std::to_string(i),paths);
            }
        }
      if (name=="cuboctahedron") contacts("tt",m,3);
      if (name=="truncated-tetrahedron") contacts("th",m,6);
      if (name=="icosidodecahedron") contacts("tp",m,5);
    }
  for (double level:{.85,1.5,2.})
    {
      std::vector<ix::polygon> faces;
      for (auto& face:ts::cube_section(level)) faces.push_back(std::move(face.vertices));
      record("section:"+std::format("{:g}",level),faces);
    }
  record("chart",izzi::polyhedral::midpoint_triangles({-.5,0},{.5,0},{0,std::numbers::sqrt3/2}));
}
void radial()
{
  for (int stage=0;stage<=14;++stage)
    {
      tf::radial_packing packing;
      for (int i=0;i<6;++i)
        packing.travel[i]=stage==13 ? -1./6 : stage==14 ? 1./5 : (stage>i && stage<=i+6 ? 1./6 : 0);
      std::vector<std::vector<ph::vec2>> blades;
      for (const auto& face:tf::project(packing))
        {
          auto& p=blades.emplace_back();
          for (auto v:face.vertices) p.push_back({v[0],-v[1]});
        }
      record("packing:"+std::to_string(stage),blades);
    }
  for (int law=0;law<2;++law) for (int hole=0;hole<2;++hole)
    for (int phase=0;phase<2;++phase) for(int diag=0;diag<2;++diag)
      {
        tf::polar_grid grid{12,3,hole*.35,12,law?tf::radial_law::equal_width:tf::radial_law::equal_area,
                            bool(phase),bool(diag)};
        std::vector<std::tuple<int,int,int,double,izzi::vrange>> cells;
        for (auto& c:tf::polar_cells(grid)) cells.emplace_back(c.band,c.sector,c.half,c.area,std::move(c.outline));
        record(std::format("polar:{}{}{}{}",law,hole,phase,diag),cells);
      }
}
}
int main()
{
  std::cout.imbue(std::locale::classic());
  std::cout << std::setprecision(14);
  folds(); planes(); radial();
  return std::cout ? 0 : 1;
}
