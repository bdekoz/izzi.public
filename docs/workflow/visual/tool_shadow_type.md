# AtkinsonNextEL shadow type for signage

[Manual](../../../index.md) › [Workflows](../index.md) › [Visual](index.md)

Three families model 100 mm ExtraLight capitals on a south-facing wall. Each
has five OpenType styles, one for each solar hour from 07:00 to 19:00 in
three-hour steps. Choose the mounting first, then the hour.

| Family | Mounting | What prints |
| --- | --- | --- |
| Outside (v1) | Letters stand 6 mm proud of the wall. | The face and its cast shadow form one silhouette in monochrome. Morning shadows fall left, noon shadows fall down, and evening shadows fall right. |
| Incised (v2) | Upright letters are cut 6 mm into the wall. | The rim shades part of the recessed floor. At noon, the crossbar of **H** fills with shadow. The one-ink outline prints the shaded floor alone. |
| Incised-CCW90 (v3) | The recessed line of type is mounted 90° counterclockwise. | The sun stays fixed to the wall. At noon the shadow crosses the stems of **H**. Set the text horizontally in this family, then rotate the whole frame once. |

## Compare the noon shadows

At 13:00 in the model, sunlight falls straight down the wall. Follow the
crossbar of **H** across the three proofs. The Outside face casts onto the wall
below it. In the upright recess, the rim shades the crossbar. After the
quarter turn, the long stems cross the light and take the shade. The letters
keep the same cap height in all three views.

| [Outside](specimens/outside-13.svg) | [Incised](specimens/incised-13.svg) | [Incised-CCW90](specimens/incised-ccw90-13.svg) |
| --- | --- | --- |
| ![Upright H and e with dark raised faces and a gray cast below them](specimens/outside-13.svg) | ![Upright H and e with amber recessed floors and a dark crossbar on H](specimens/incised-13.svg) | ![H and e read bottom to top, with dark shade across the turned stems of H](specimens/incised-ccw90-13.svg) |

The full checkout specimens show all five hours and the effect of turning an
already printed upright proof. Outside sheet · Incised sheet · CCW90 sheet · Noon mounting comparison

## Choose a font

| Local solar time | Outside OTF | Incised OTF | Incised-CCW90 OTF |
| --- | --- | --- | --- |
| 07:00 | Outside 07 | Incised 07 | CCW90 07 |
| 10:00 | Outside 10 | Incised 10 | CCW90 10 |
| 13:00 | Outside 13 | Incised 13 | CCW90 13 |
| 16:00 | Outside 16 | Incised 16 | CCW90 16 |
| 19:00 | Outside 19 | Incised 19 | CCW90 19 |

In the checkout, the OTFs and specimens live under `outputs/type-experiment-shadow/v1/`,
`v2/` and `v3/`. Install the chosen OTF and select the family and two-digit
hour in the font menu. Some applications display a single name such as
**AtkinsonNextEL Outside 07**. Color-capable renderers draw the Outside face
over a translucent gray shadow. The Incised specimens distinguish the sunlit
floor from the interior shadow. [Incised projection and measurement](../../development/sessions/20261128.type_experiments_shadow_v2.md) · [CCW90 mounting and setting](../../development/sessions/20261128.type_experiments_shadow_v3.md)

To print the modeled 100 mm cap height, set the type at **424.35 pt** and print
at 100% scale. Measure a flat capital such as H from baseline to cap line in
the reading frame. [Outside projection and measurements](../../development/sessions/20261121.type_experiment_shadow.md#implemented-v1)

## Rebuild and verify

Run from the repository root with Python 3, `venv`, pip and the HarfBuzz
`hb-shape` command available.

```sh
make type-experiment-shadow-v1
make check-type-experiment-shadow-v1
make type-experiment-shadow-v2
make check-type-experiment-shadow-v2
make type-experiment-shadow-v3
make check-type-experiment-shadow-v3
```

Each build writes five fonts, the specimen and the license. V2 and v3 also
write a measured sweep and an SVG proof. To use a separate output, pass the
same override to the build and the check. Use `TYPE_SHADOW_OUTPUT` for v1,
`TYPE_SHADOW_V2_OUTPUT` for v2 and `TYPE_SHADOW_V3_OUTPUT` for v3.
`TYPE_SHADOW_VENV` selects the dependency environment shared by all three.
After a Python minor-version upgrade, use a fresh environment path so Make
installs the pinned packages for that interpreter.

To refresh the three public SVGs, run
`python3 scripts/render-shadow-type-specimens.py` with fontTools installed.
The script reads the 13:00 OTFs, preserving their advance widths, color layers
and opacity. It turns the CCW90 line once into wall coordinates. Pass
`--output DIR` to write a comparison set elsewhere.

The checks cover shaping, spacing, color layers and monochrome output. The
Incised checks compare exported shadows with rays traced through the source
glyphs. Generator · Outside checks · Incised checks

The bundled source is the SIL Open Font License edition of ExtraLight. The
resulting fonts cover 362 Unicode characters. Include the supplied license when
redistributing the fonts. [Pinned upstream release](https://github.com/googlefonts/atkinson-hyperlegible-next/tree/5d633f80fc654ef5fffa7cfc257528685158dcef) · Distribution license
