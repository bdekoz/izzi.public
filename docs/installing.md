# Installing and consuming

From the Izzi source checkout, this Unix shell example installs the C++20
headers and schemas, builds a separate program against that installation and
prints `Cube has 6 faces`. It requires CMake 3.20 or later and a C++20
compiler. The files live in `build/quickstart` by default. Set
`IZZI_QUICKSTART_DIR` to another empty directory to keep them elsewhere.

<!-- docs-example: install-quickstart -->
```sh
izzi_source=$PWD
work=${IZZI_QUICKSTART_DIR:-"$PWD/build/quickstart"}
mkdir -p "$work/consumer"
cd "$work"

cmake -S "$izzi_source" -B izzi-build -DBUILD_TESTING=OFF \
  -DCMAKE_INSTALL_PREFIX="$PWD/prefix"
cmake --install izzi-build --component Development

cat > consumer/CMakeLists.txt <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(izzi_consumer LANGUAGES CXX)
find_package(izzi 4 CONFIG REQUIRED)

add_executable(my-program main.cc)
target_link_libraries(my-program PRIVATE izzi::izzi)

enable_testing()
add_test(NAME cube COMMAND my-program)
CMAKE

cat > consumer/main.cc <<'CPP'
#include <izzi-polyhedra.h>
#include <iostream>

int main()
{
  const auto cube = izzi::polyhedra::convex_mesh("cube");
  std::cout << "Cube has " << cube.faces.size() << " faces\n";
}
CPP

cmake -S consumer -B consumer-build -DCMAKE_PREFIX_PATH="$PWD/prefix"
cmake --build consumer-build --config Release
ctest --test-dir consumer-build -C Release --verbose
```

In your own project, pass the **installation prefix** to
`CMAKE_PREFIX_PATH` when configuring the consumer. CMake uses it to find
`izziConfig.cmake`. Linking `izzi::izzi` supplies the include directory
and the C++20 requirement. The Development component installs directly
from the configured header-only project.

Use `izzi-svg.h` for SVG authoring, `izzi-geometry.h` to draw points,
curves, polygons and polyhedra, or `izzi-polyhedra.h` for mesh calculations.
The installation includes the solid catalog and header fragments. Public
schemas, including graph and Screen Glitch, are versioned independently and
installed under `share/izzi/schemas`. [Geometry headers and example](development/20261129.non_platonic_geometry.md#header-names-and-call-sites)

Run `make docs-release-check` from the Izzi source checkout to exercise
this walkthrough. `make check-install` also verifies build-tree discovery,
relocation, exact inventories and external consumers.
[Build and release checks](building.md#documentation-checks-and-api-generation)
