// SPDX-License-Identifier: GPL-3.0-or-later
// Supply the study plates with Izzi's resolved girih ink and indexed solids.
#include "izzi-polyhedra.h"
#include "izzi-svg-guilloche.h"
#include <iomanip>
#include <iostream>

namespace g = izzi::guilloche;
namespace ph = izzi::polyhedra;

void write_girih()
{
  g::arabesque_spec spec;
  spec.recipe = g::arabesque_recipe::girih10;
  spec.rows = spec.columns = 1;
  spec.pitch = 1;
  spec.clearance = 0;
  spec.interlace = false;
  const auto graph = g::resolve_arabesque_topology(spec);

  g::scene_spec scene;
  scene.id = "girih-study";
  scene.title = "Girih tile ports";
  scene.plates = {{"ink", "#182E31", .02}};
  scene.compositions.push_back(g::make_arabesque({0, 0}, spec));
  const auto resolved = g::resolve(scene);
  for (std::size_t i = 0; i < graph.faces.size(); ++i)
    {
      const auto& face = graph.faces[i];
      std::cout << "tile " << face.kind;
      for (auto v : face.vertices)
        std::cout << ' ' << graph.vertices[v].x << ' ' << graph.vertices[v].y;
      std::cout << '\n';
      const auto prefix = "-tile-" + std::to_string(i) + "-port-";
      std::size_t count = 0;
      for (const auto& path : resolved.paths)
        if (path.id.find(prefix) != std::string::npos)
          {
            const auto a = path.points.front(), b = path.points.back();
            std::cout << "strap " << face.kind << ' ' << a.x << ' ' << a.y
                      << ' ' << b.x << ' ' << b.y << '\n';
            ++count;
          }
      if (count != 2 * face.vertices.size())
        throw std::runtime_error("expected two unbroken rays per girih edge");
    }
}

void write_solid(std::string_view name)
{
  const auto mesh = ph::convex_mesh(name);
  for (const auto& v : mesh.vertices)
    std::cout << "vertex " << name << ' ' << v[0] << ' ' << v[1] << ' ' << v[2] << '\n';
  for (const auto& face : mesh.faces)
    {
      std::cout << "face " << name;
      for (auto v : face) std::cout << ' ' << v;
      std::cout << '\n';
    }
  if (name == "icosahedron")
    {
      const auto net = ph::unfold_with_hinges(mesh);
      for (std::size_t i = 0; i < mesh.faces.size(); ++i)
        {
          std::cout << "net " << i;
          for (auto v : mesh.faces[i])
            {
              const auto p = net.faces[i].at(v);
              std::cout << ' ' << p[0] << ' ' << p[1];
            }
          std::cout << '\n';
        }
      for (const auto& h : net.hinges)
        std::cout << "hinge " << h.parent << ' ' << h.child << ' '
                  << h.vertices.first << ' ' << h.vertices.second << '\n';
    }
}

int main()
{
  std::cout << std::setprecision(17);
  write_girih();
  write_solid("rhombic-triacontahedron");
  write_solid("icosahedron");
  return std::cout ? 0 : 1;
}
