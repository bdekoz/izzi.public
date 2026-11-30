# Installing and consuming

Back: [izzi](../README.md)

Install the canonical header-only package to a local prefix and consume it
through the exported target:

```sh
cmake -S . -B build/install \
  -DBUILD_TESTING=OFF \
  -DCMAKE_INSTALL_PREFIX="$PWD/build/prefix"
cmake --build build/install --target install
```

A downstream CMake project can then use:

```cmake
find_package(izzi 4 CONFIG REQUIRED)
target_link_libraries(my-program PRIVATE izzi::izzi)
```

The installation includes the `izzi-*` headers and their include fragments.
Use `izzi-svg.h` for general SVG authoring, `izzi-geometry.h` to draw points,
curves, polygons, and polyhedra, or `izzi-polyhedra.h` for mesh calculations
using only the C++20 standard library. The package includes the solid catalog.
[Geometry headers and example](development/20261129.non_platonic_geometry.md#header-names-and-call-sites)

Run `make check-install` to verify build-tree discovery, relocated canonical
installation, exact inventories, and external consumers.

The public schemas, including graph and Screen Glitch composition schemas,
are installed below `share/izzi/schemas`. They are versioned independently
from the CMake package.
