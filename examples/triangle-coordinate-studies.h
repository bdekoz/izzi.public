// SPDX-License-Identifier: GPL-3.0-or-later
// Model geometry for the coordinate and folding plate, before SVG projection.
#ifndef IZZI_EXAMPLES_TRIANGLE_COORDINATE_STUDIES_H
#define IZZI_EXAMPLES_TRIANGLE_COORDINATE_STUDIES_H 1

#include "izzi-polyhedral-mesh.h"
#include "izzi-svg-radial-fill-triangle.h"
#include <cstdint>
#include <numbers>

namespace triangle_studies {
namespace ph = izzi::polyhedra;
using ph::vec3;

struct panel
{
  unsigned id;
  std::vector<vec3> vertices; // Wound outward, including the underside of the net.
};

/// Section of [0,1]^4 by x+y+z+w = level, in an orthonormal 3D frame.
inline std::vector<panel> cube_section(double level)
{
  if (!(level > 0 && level < 4)) throw std::invalid_argument("section level must be in (0,4)");
  // The three columns span the slicing plane. All annihilate its (1,1,1,1) normal.
  constexpr std::array<vec3, 4> basis{{{.5,.5,.5}, {.5,-.5,-.5},
                                        {-.5,.5,-.5}, {-.5,-.5,.5}}};
  std::vector<panel> panels;
  for (unsigned axis = 0; axis < 4; ++axis)
    for (unsigned side : {0u, 1u})
      {
        // Intersect one bounding cube. Its vertices cycle through the
        // permutations of (lo, mid, hi) on the plane u+v+w = sum.
        const double sum = level - side;
        if (sum <= 0 || sum >= 3) continue;
        const double lo = std::max(0.0, sum - 2), hi = std::min(1.0, sum);
        const double mid = sum - lo - hi;
        const std::array<vec3, 6> ring{{{lo,mid,hi}, {mid,lo,hi}, {hi,lo,mid},
                                       {hi,mid,lo}, {mid,hi,lo}, {lo,hi,mid}}};
        auto& face = panels.emplace_back(panel{2 * axis + side, {}}).vertices;
        for (const auto& perm : ring)
          {
            vec3 p{};
            unsigned j = 0;
            for (unsigned i = 0; i < 4; ++i)
              {
                const double coord = i == axis ? double(side) : perm[j++];
                for (unsigned k = 0; k < 3; ++k) p[k] += coord * basis[i][k];
              }
            if (face.empty() || face.back() != p) face.push_back(p);
          }
        if (face.front() == face.back()) face.pop_back();
        const auto normal = ph::cross(ph::sub(face[1], face[0]), ph::sub(face[2], face[0]));
        if ((side ? 1 : -1) * ph::dot(normal, basis[axis]) < 0)
          std::reverse(face.begin(), face.end());
      }
  return panels;
}

/// The base stays fixed. Each wing rotates rigidly about its own base edge.
inline std::vector<panel> folding_tetrahedron(std::array<double, 3> fractions)
{
  constexpr std::array<vec3, 3> base{{{0,1,0}, {-std::numbers::sqrt3/2,-.5,0},
                                      {std::numbers::sqrt3/2,-.5,0}}};
  std::vector<panel> panels{{0, {base[0], base[2], base[1]}}};
  for (unsigned i = 0; i < 3; ++i)
    {
      const double fraction = fractions[i];
      if (!(fraction >= 0 && fraction <= 1)) throw std::invalid_argument("fold fraction must be in [0,1]");
      const double angle = fraction * std::acos(-1.0/3.0);
      const auto a = base[i], b = base[(i+1) % 3];
      // The hinge midpoint is half a base radius from the center. The
      // free tip is three times that distance from the hinge.
      const double radial = fraction == 1 ? 0 : 1 + 3 * std::cos(angle);
      const vec3 tip{(a[0]+b[0])/2 * radial, (a[1]+b[1])/2 * radial, 1.5 * std::sin(angle)};
      panels.push_back({i+1, {a, b, tip}});
    }
  return panels;
}

/// A signed change of panel angle at vertex row i+j, measured in radians.
struct crease { int diagonal; double turn; };

/// Across-sheet distance and height at each hinge, relative to the central strip.
inline std::vector<std::array<double,2>> fold_section(int n, const std::vector<crease>& creases)
{
  if (n < 1 || n > 256) throw std::invalid_argument("folded lattice needs 1..256 cells per side");
  const int last = 2*n;
  std::vector<double> turns(last);
  for (auto [diagonal, turn] : creases)
    {
      if (diagonal <= 0 || diagonal >= last || !std::isfinite(turn))
        throw std::invalid_argument("crease must lie on an interior lattice diagonal");
      turns[diagonal] += turn;
      if (!std::isfinite(turns[diagonal]))
        throw std::invalid_argument("accumulated crease turn exceeds the numeric range");
    }
  // Integrate the folded cross-section from the fixed strip in both
  // directions. Distance along the hinge is independent of this rotation.
  constexpr double altitude = std::numbers::sqrt3 / 2;
  std::vector<std::array<double,2>> section(last+1);
  const auto advance = [&](int from, int to, double tilt) {
    if (!std::isfinite(tilt))
      throw std::invalid_argument("combined crease angles exceed the numeric range");
    const double step = (to-from)*altitude;
    section[to] = {section[from][0] + step*std::cos(tilt), section[from][1] + step*std::sin(tilt)};
  };
  double tilt = 0;
  for (int k = n; k < last; ++k)
    {
      if (k != n) tilt += turns[k];
      advance(k, k+1, tilt);
    }
  tilt = 0;
  for (int k = n; k > 0; --k)
    {
      tilt -= turns[k];
      advance(k, k-1, tilt);
    }
  return section;
}

/// Two equilateral triangles per rhombus, with the same IDs for every fold.
template<class Vertex> ph::mesh lattice_mesh(int n, Vertex vertex)
{
  ph::mesh result;
  for (int j = 0; j <= n; ++j)
    for (int i = 0; i <= n; ++i)
      result.vertices.push_back(vertex(i,j));
  for (int j = 0; j < n; ++j)
    for (int i = 0; i < n; ++i)
      {
        const std::size_t a = j*(n+1)+i, b = a+1, d = a+n+1, c = d+1;
        result.faces.push_back({a,b,d});
        result.faces.push_back({b,c,d});
      }
  for (const auto& f : result.faces) ph::detail::add_edges(result.edges, f);
  return result;
}

inline std::vector<panel> mesh_panels(const ph::mesh& model)
{
  std::vector<panel> panels;
  for (const auto& f : model.faces)
    {
      auto& p = panels.emplace_back(panel{static_cast<unsigned>(panels.size()), {}});
      for (auto v : f) p.vertices.push_back(model.vertices[v]);
    }
  return panels;
}

/// Fold the sheet along parallel mesh edges. The strip starting at row n stays fixed.
inline ph::mesh folded_mesh(int n, const std::vector<crease>& creases)
{
  const auto section = fold_section(n, creases);
  return lattice_mesh(n, [&](int i, int j) -> vec3 {
    const auto [across, z] = section[i+j];
    return {across, (j-i)*.5, z};
  });
}

/// Six 60-degree material sectors meet at a lattice vertex. Four form the
/// equilateral faces of a square pyramid. Two fold back onto its fourth face.
inline ph::mesh center_pyramid(int n, unsigned tuck = 0, bool other_center = false,
                                         bool inverted = false)
{
  if (n < 2 || n > 256 || tuck >= 6) throw std::invalid_argument("invalid pyramid sheet or tuck");
  const int apex_i = other_center ? (n+1)/2 : n/2, apex_j = n-apex_i;
  constexpr std::array<std::array<int,2>,6> axes{{{1,0},{0,1},{-1,1},{-1,0},{0,-1},{1,-1}}};
  constexpr std::array<std::array<double,2>,6> rays{{{.5,.5},{-.5,.5},{-.5,-.5},
                                                     {.5,-.5},{.5,.5},{.5,-.5}}};
  const double slope = (inverted ? 1. : -1.) / std::numbers::sqrt2;
  return lattice_mesh(n, [&](int i, int j) -> vec3 {
    const int x = i-apex_i, y = j-apex_j;
    for (unsigned s = 0; s < axes.size(); ++s)
      {
        const auto a = axes[s], b = axes[(s+1)%6];
        const int u = x*b[1]-y*b[0], v = a[0]*y-a[1]*x;
        if (u < 0 || v < 0) continue;
        const auto p = rays[(s+tuck)%6], q = rays[(s+tuck+1)%6];
        return {u*p[0]+v*q[0], u*p[1]+v*q[1], (u+v)*slope};
      }
    throw std::logic_error("lattice vertex outside all six sectors");
  });
}

inline std::vector<panel> folded_lattice(int n, const std::vector<crease>& creases)
{ return mesh_panels(folded_mesh(n, creases)); }

inline izzi::vvranges polar_cells(int sectors, int bands, double hole, int steps)
{
  izzi::vvranges outlines;
  for (auto& cell : izzi::triangle_fills::polar_cells({sectors, bands, hole, steps}))
    outlines.push_back(std::move(cell.outline));
  return outlines;
}
} // namespace triangle_studies
#endif
