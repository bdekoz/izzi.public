# Roulette curves

[Manual](../../../index.md) › [Patterns](index.md)

Trace a point on a circle as it rolls. Along a line the trace is a trochoid.
Around a fixed circle, rolling outside gives an epitrochoid and rolling
inside gives a hypotrochoid. Try changing the distance from the rolling
center to the tracing point. In the [rolling-curve grid](../../../examples/curves-roulette.cc)
each row holds the two radii fixed. At the rolling radius the trace develops
cusps in the 5:2 row. Farther out it forms loops.

[Compare eleven rolling geometries at nine tracing distances](images/roulette.png)

## Choose the output

| Result | Header and call |
| --- | --- |
| Open curve along a line | [izzi-svg-curves-roulette.h](../../html/izzi-svg-curves-roulette_8h.html) supplies `izzi::trochoid_config` and `izzi::make_trochoid_path`. |
| Closed curve or samples | Use `izzi::roulette_kind` with `izzi::roulette_config` and `izzi::make_roulette_path` or `izzi::sample_roulette`. |
| One curve in a registered ink plate | [izzi-svg-guilloche.h](../../html/namespaceizzi_1_1guilloche.html) supplies `izzi::guilloche::roulette_spec` with its own `izzi::guilloche::roulette_kind`. |

Both enums have `epitrochoid` and `hypotrochoid` members. Use the type
of the receiving API. For `rational_closed` the guilloche resolver maps
each member by name to the SVG sampler. The guilloche specification also
offers `open_cycle` with an explicit `open_turns`.

## From one curve to a family

Save this as `roulette.cc`. A 5:2 radius ratio closes in two orbits.
At 192 samples per orbit the direct call returns 385 points including the
closing endpoint. The plate uses the same curve five times, varying the
initial angle by 0.06 radians between lines.

![Five closely spaced loops meet at a shared center](images/roulette-phases.png)

{% raw %}
```cpp
#include <izzi-svg-curves-roulette.h>
#include <izzi-svg-guilloche.h>
#include <iostream>

int main()
{
  const izzi::roulette_config curve{5, 2, 3, 0, 192};
  const auto points = izzi::sample_roulette(
      {100, 100}, 14, izzi::roulette_kind::hypotrochoid, curve);
  if (points.size() != 385) return 1;

  namespace g = izzi::guilloche;
  g::roulette_spec trace{g::roulette_kind::hypotrochoid,
                         g::closure_mode::rational_closed, 5, 2, 3};
  g::composition_spec group;
  group.id = "loops";
  group.centerline = {{100, 100}, 14, trace};
  group.family.count = 5;
  group.family.phase_step = 0.06;

  g::scene_spec sheet;
  sheet.id = "roulette";
  sheet.title = "Five phases of a hypotrochoid";
  sheet.width = sheet.height = 200;
  sheet.background_color = "#FAFAF7";
  sheet.plates = {{"ink", "#193B50", 0.7}};
  sheet.compositions = {group};
  std::cout << g::render_svg(sheet);
}
```
{% endraw %}

From the source checkout, run

```sh
c++ -std=c++20 -Isrc roulette.cc -o roulette
./roulette > roulette.svg
```

Set `phase_step` to zero. The five paths now coincide. Compare this
with [moving copies around a common center](../../composition/index.md#repeating-a-form).
For a printing example, see the [Anniversary portrait frame](../../development/sessions/20261121.guilloche_anniversary_24_stage_6_photo.md).
