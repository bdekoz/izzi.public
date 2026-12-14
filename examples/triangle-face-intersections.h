// SPDX-License-Identifier: GPL-3.0-or-later
// Bounded intersections of planar convex face rings, in model coordinates.
#ifndef IZZI_EXAMPLES_TRIANGLE_FACE_INTERSECTIONS_H
#define IZZI_EXAMPLES_TRIANGLE_FACE_INTERSECTIONS_H 1
#include "izzi-polyhedral-mesh.h"
#include <limits>
#include <span>
namespace triangle_studies {
namespace intersections {
using namespace izzi::polyhedra;
using polygon = std::vector<vec3>;
enum class kind { disjoint, point, segment, coplanar };
struct contact { std::size_t first, second; kind type; polygon points; };

inline vec3 mix(vec3 a, vec3 b, double t)
{ return {std::lerp(a[0],b[0],t),std::lerp(a[1],b[1],t),std::lerp(a[2],b[2],t)}; }

inline double length(vec3 v) { return std::hypot(v[0],v[1],v[2]); }

inline polygon scaled_face(const mesh& m, std::size_t face, double scale)
{
  if (!std::isfinite(scale) || scale <= 0) throw std::invalid_argument("invalid face scale");
  const auto& ids = m.faces.at(face);
  vec3 center{};
  for (auto id : ids)
    for (unsigned k=0; k<3; ++k) center[k] += m.vertices.at(id)[k]/ids.size();
  polygon points;
  for (auto id : ids) points.push_back(mix(center,m.vertices.at(id),scale));
  return points;
}

inline void add_unique(polygon& points, vec3 p, double eps)
{
  if (std::none_of(points.begin(),points.end(),[&](vec3 q){ return length(sub(p,q))<=eps; }))
    points.push_back(p);
}

// Clip against a half-space. With boundary_only, collect just the intersection with the plane.
inline polygon clip(const polygon& poly, vec3 origin, vec3 normal, double eps, bool boundary_only)
{
  polygon out;
  for (std::size_t i=0; i<poly.size(); ++i)
    {
      const auto a=poly[i], b=poly[(i+1)%poly.size()];
      const double da=dot(sub(a,origin),normal), db=dot(sub(b,origin),normal);
      if (std::abs(da)<=eps || (!boundary_only && da>eps)) add_unique(out,a,eps);
      if ((da>eps && db < -eps) || (da < -eps && db>eps))
        add_unique(out,mix(a,b,da/(da-db)),eps);
    }
  return out;
}

inline contact intersect(std::size_t first, const polygon& a, std::size_t second, const polygon& b)
{
  if (a.size()<3 || b.size()<3) throw std::invalid_argument("intersection needs two face rings");
  const auto normal=[](const polygon& p){return unit(cross(sub(p[1],p[0]),sub(p[2],p[0])));};
  const auto na=normal(a), nb=normal(b), axis=cross(na,nb);
  const double eps=1e-10*std::max(length(sub(a[1],a[0])),length(sub(b[1],b[0])));
  polygon points;
  if (length(axis)<1e-12)
    {
      if (std::abs(dot(na,sub(b[0],a[0])))<=eps)
        {
          points=a;
          for (std::size_t i=0; i<b.size() && !points.empty(); ++i)
            points=clip(points,b[i],unit(cross(nb,sub(b[(i+1)%b.size()],b[i]))),eps,false);
        }
    }
  else
    {
      const auto pa=clip(a,b[0],nb,eps,true), pb=clip(b,a[0],na,eps,true);
      if (!pa.empty() && !pb.empty())
        {
          const auto dir=unit(axis), origin=pa[0];
          const auto interval=[&](const polygon& p) {
            double lo=dot(sub(p[0],origin),dir), hi=lo;
            for (auto v:p) {const auto t=dot(sub(v,origin),dir);lo=std::min(lo,t);hi=std::max(hi,t);}
            return std::pair{lo,hi};
          };
          const auto [a0,a1]=interval(pa); const auto [b0,b1]=interval(pb);
          const double lo=std::max(a0,b0), hi=std::min(a1,b1);
          if (lo<=hi+eps)
            for (double t : {lo,hi})
              add_unique(points,{origin[0]+t*dir[0],origin[1]+t*dir[1],origin[2]+t*dir[2]},eps);
        }
    }
  const auto type=points.size()>2 ? kind::coplanar : points.size()==2 ? kind::segment
                                      : points.size()==1 ? kind::point : kind::disjoint;
  return {first,second,type,std::move(points)};
}
} // namespace intersections
} // namespace triangle_studies
#endif
