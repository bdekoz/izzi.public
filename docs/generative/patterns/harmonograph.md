# Damped harmonograph

[Manual](../../../index.md) › [Patterns](index.md)

Two oscillations move a pen horizontally and vertically. Both shrink
as time passes. Their frequency ratio determines when the pen returns
to the same phase, and the damping determines how far inward it has moved.

## Compare two frequency ratios

In the [original example](../../../examples/curves-harmonic-1.cc) the octave
and fifth also differ in damping and duration. To isolate the ratio,
give both curves the same initial amplitude, damping and twelve horizontal
cycles. Save this as `harmonograph.cc`.

![The octave gives nested U shapes at left and the fifth gives crossing loops at right](images/harmonograph-ratios.png)

```cpp
#include <izzi-svg-curves-damped-harmonograph.h>
#include <iostream>

int main()
{
  const auto octave = generate_damped_harmonograph({110, 110}, 95, 2.0, 0.02, 12);
  const auto fifth  = generate_damped_harmonograph({330, 110}, 95, 1.5, 0.02, 12);
  if (octave.empty() || fifth.empty()) return 1;
  std::cout << R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 440 220">)"
            << R"(<g fill="none" stroke="#193B50" stroke-width="0.8">)"
            << "<path d=\"" << octave << "\"/><path d=\"" << fifth
            << "\"/></g></svg>\n";
}
```

Run these commands from the source checkout and open `harmonograph.svg`.

```sh
c++ -std=c++20 -Isrc harmonograph.cc -o harmonograph
./harmonograph > harmonograph.svg
```

On the left the vertical oscillator completes two cycles for each
horizontal cycle. The pen returns to the same side of the center after
each turn, drawing nested U shapes. On the right the ratio is 3:2. After
one turn the pen reaches the opposite side. Follow the crossing lines for
two turns to see the phase repeat. Change both damping values to `0.04`
to open the first few intervals and draw the later turns closer to the center.

## From two oscillations to three

The [harmonograph header](../../html/izzi-svg-curves-damped-harmonograph_8h.html)
returns SVG path data. `generate_damped_harmonograph` uses 64 cubic segments
per complete horizontal cycle. `generate_triple_harmonograph` adds a second
vertical frequency with its own phase in radians and uses 120 segments per
cycle. Both truncate fractional segment counts. Use positive durations
that provide at least one segment.

[Interval and drift grid](../../../examples/curves-harmonic-4.cc) · [Three-frequency drawing](../../../examples/curves-harmonic-3.cc) · [Combining forms](../../composition/index.md#combining-forms)

![Harmonograph studies varying the interval and drift](images/harmonograph-parameter.png)
