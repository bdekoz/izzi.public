# AtkinsonNextEL Outside v1

AtkinsonNextEL Outside turns Atkinson Hyperlegible Next ExtraLight into five
signage fonts. Each style shows the same letters on a south-facing wall at a
different solar hour. The morning shadows fall left, the 13:00 shadow falls
straight down, and the evening shadows fall right.

The words East Gate, letterforms and numerals rendered at each of the five solar hours

## Choose a font

| Local solar time | Shadow | Installable OTF |
| --- | --- | --- |
| 07:00 | Long, left | AtkinsonNextEL-Outside-07.otf |
| 10:00 | Down and left | AtkinsonNextEL-Outside-10.otf |
| 13:00 | Straight down | AtkinsonNextEL-Outside-13.otf |
| 16:00 | Down and right | AtkinsonNextEL-Outside-16.otf |
| 19:00 | Long, right | AtkinsonNextEL-Outside-19.otf |

Install the desired OTFs, then choose **AtkinsonNextEL Outside** and the two-digit
hour in the font menu. In applications that list each style as a separate family,
look for a name such as **AtkinsonNextEL Outside 07**. Color-capable renderers
draw the letter in the selected text color over a translucent gray shadow.
Monochrome renderers print the combined outline in one ink.

To print the modeled 100 mm cap height, set the type at **424.35 pt** and print
at 100% scale. Measure a flat capital such as H. The model places the letterface
6 mm in front of the wall. [Projection assumptions and shadow measurements](../development/sessions/20261121.type_experiment_shadow.md#implemented-v1)

## Rebuild and verify

Run from the repository root with Python 3, `venv`, pip and the HarfBuzz
`hb-shape` command available.

```sh
make type-experiment-shadow-v1
make check-type-experiment-shadow-v1
```

The build writes five OTFs, the specimen and the license under
`outputs/type-experiment-shadow/v1/`. To build and check in a separate
directory, pass the same `TYPE_SHADOW_OUTPUT` path to both commands.
The check covers glyph bounds and spacing, accent placement, the color layers,
and the printed silhouettes. Generator · Verification script

The bundled source is the SIL Open Font License edition of ExtraLight. The
resulting fonts cover 362 Unicode characters. Include the supplied license when
redistributing the fonts. [Pinned upstream release](https://github.com/googlefonts/atkinson-hyperlegible-next/tree/5d633f80fc654ef5fffa7cfc257528685158dcef) · Distribution license
