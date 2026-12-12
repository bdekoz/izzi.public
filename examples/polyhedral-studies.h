// Caller-defined surfaces and fold tree for the last two atlas plates.
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef IZZI_EXAMPLES_POLYHEDRAL_STUDIES_H
#define IZZI_EXAMPLES_POLYHEDRAL_STUDIES_H 1

#include "izzi-polyhedra.h"

namespace atlas {
namespace ph = izzi::polyhedra;

inline std::vector<ph::vec3> ring(unsigned n, double z)
{
  std::vector<ph::vec3> points;
  for (unsigned i = 0; i < n; ++i)
    {
      const double angle = 2*std::numbers::pi*i/n;
      points.push_back({-std::sin(angle), std::cos(angle), z});
    }
  return points;
}

inline ph::circuit_surface pentagram()
{ return ph::make_circuit_surface(ring(5,0), {{{{0,2,4,1,3}}}}); }

inline ph::circuit_surface hexagram()
{ return ph::make_circuit_surface(ring(6,0), {{{{0,2,4},{1,3,5}}}}); }

// A strip on z = x/2 passes through the middle of a square on z = 0.
inline ph::circuit_surface sheets()
{
  return ph::make_circuit_surface(
    {{-1,-1,0},{1,-1,0},{1,1,0},{-1,1,0},
     {-2,-0.8,-1},{2,0.2,1},{2,0.8,1},{-2,-0.2,-1}},
    {{{{0,1,2,3}}}, {{{4,5,6,7}}}});
}

// Attach both caps to a single strip of rectangles. Supply the cap joins
// first to demonstrate that the parent links, not the array order, set the root.
inline std::pair<ph::mesh,std::vector<ph::hinge>> prism(unsigned n)
{
  if (n < 4) throw std::invalid_argument("the atlas strip needs at least four sides");
  auto vertices = ring(n,-0.55);
  const auto top = ring(n,0.55);
  vertices.insert(vertices.end(),top.begin(),top.end());
  std::vector<std::vector<std::size_t>> faces(2);
  const unsigned a = n/4, b = n-1-a;
  std::vector<ph::hinge> tree{{2+a,0,{a,a+1}}, {2+b,1,{n+b,n+b+1}}};
  for (unsigned i = 0; i < n; ++i)
    {
      const unsigned j = (i+1)%n;
      faces[0].push_back(n-1-i);
      faces[1].push_back(n+i);
      faces.push_back({i,j,n+j,n+i});
      if (i) tree.push_back({i+1,i+2,{i,n+i}});
    }
  return {ph::make_mesh(std::move(vertices),std::move(faces)), std::move(tree)};
}
} // namespace atlas
#endif
