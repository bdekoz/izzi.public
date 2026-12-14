# Installing and consuming

[Manual](../index.md)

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
find_package(izzi 5 CONFIG REQUIRED)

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
installed under `share/izzi/schemas`. [Geometry headers and example](generative/geometry.md#header-names-and-call-sites)

Run `make docs-release-check` from the Izzi source checkout to exercise
this walkthrough. `make check-install` also verifies build-tree discovery,
relocation, exact inventories and external consumers.
[Build and release checks](building.md#documentation-checks-and-api-generation)

## Migrating from Izzi 4

1. Request version 5 in `find_package` as shown above. Keep your existing
   headers and the CMake target `izzi::izzi`.
2. Change the leading C++ qualifier `svg::` to `izzi::`. For example,
   `svg::svg_element` becomes `izzi::svg_element` and
   `svg::graph::graph_document` becomes `izzi::graph::graph_document`.
   Existing `izzi::` calls stay the same. Replace `using namespace svg;`
   with qualified names or individual declarations such as
   `using izzi::make_circle;`.
3. Rebuild your application and any libraries that use Izzi types together.
   The namespace changes the C++ symbols even though the drawing format
   and JSON schemas stay the same.

If a dependency still refers to `svg::`, include `<izzi-compat-svg.h>`
before that dependency in each affected translation unit. This optional
header aliases the global name `svg` to `izzi` and loads no drawing APIs.
Keep including the feature headers you use. Remove the compatibility
include once the dependency has migrated.

An alias cannot be reopened. If your code declares types inside
`namespace svg`, include their Izzi definitions directly and keep your
own extensions in a separate namespace. A different library that owns
`svg` can coexist with the regular Izzi headers. In that case migrate
your calls directly and omit the alias.

[Namespace review and migration checks](development/sessions/20261213.documentation_review_6_namespaces.md)
