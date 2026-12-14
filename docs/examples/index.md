# Examples

[Manual](../../index.md)

For a first native geometry example, the polyhedral atlas pairs a flat net
with a rotatable view of the same mesh. The expanded guilloche sheet pairs
each construction with a same-scale control. For a multi-page publication,
the A4 sampler supplies its own artwork and manifest.
[Polyhedral atlas](../../outputs/polyhedral-atlas/index.html) · [Guilloche scene examples](../generative/patterns/guilloche-expanded-field.md#saved-authoring-examples) · [Publication sampler](../../examples/publication/README.md) · [Make targets](../building.md)

## From a drawing to an example book

Use the [SVG and source pairs](#as-rendered-svg) to see how a drawing was
made. The two books let you compare changes to the drawing.

- **Form book** — `make examples-forms` compares one control at a time.
  For a smaller build, [select a single form](workflows.md#individual-forms-and-scenes).
- **Composition book** — `make examples-composition` compares arrangements
  within a family and combinations across families. Try the
  [same four placements in two families](../composition/studies.md#carry-the-arrangement-to-another-family).

[Build a pilot or a full book](workflows.md) · [What each book checks](workflows.md#what-each-workflow-checks) · [HTML, plate and PDF locations](workflows.md#outputs-and-overrides)

## As rendered SVG

Open a drawing on its own in a browser to use links, video and pointer
events. The source beside each drawing produces the published SVG. Media
paths resolve against the accompanying `examples/image/` directory.

| Drawing | C++ source | What to look for |
| --- | --- | --- |
| [Ten foregrounds on Asama blue](../image/color-dyads-ten.svg) | [color-dyads-ten.cc](../../examples/color-dyads-ten.cc) | With `n = 10`, the saved plum comes first. Compare the blue letters on each disc with the ink used for its hex label. [Run the example](../generative/colors/index.md#ten-foregrounds-on-asama-blue) |
| [Standalone iframe](../../examples/iframe-1.svg) | [iframe-1.cc](../../examples/iframe-1.cc) | An XHTML iframe directly inside SVG. Browsers can leave it blank. [Referenced photograph](../../examples/image/floor-angle-shadow-blur.jpg) |
| [Iframe in a foreign object](../../examples/iframe-2.svg) | [iframe-2.cc](../../examples/iframe-2.cc) | The centered wrapper positions the iframe. Its nested source can leave the frame empty. [Referenced photograph](../../examples/image/floor-angle-shadow-blur.jpg) |
| [Native SVG image](../../examples/image-1.svg) | [image-1.cc](../../examples/image-1.cc) | The photograph starts at the page center and occupies 403 × 302 units. |
| [Visible image](../../examples/image-2.svg) | [image-2.cc](../../examples/image-2.cc) | The same placement with the image visibility set explicitly. |
| [Star-X video](../../examples/video-1.svg) | [video-1.cc](../../examples/video-1.cc) | A looping vertical player sits over a native SVG poster. [Poster](../../examples/image/star-x-video-poster.png) · [MP4](../../examples/image/star-x-0-blink-0.2s.1080p.mp4) |
| [Asama video placement](../../examples/video-2.svg) | [video-2.cc](../../examples/video-2.cc) | A 480 × 270 player is registered to the colored frame and coordinate marks. [MP4](../../examples/image/asama-0-oo-ee-oo-loop-5l.3.concat-all-ascii-white-1s.1080p-960x540.mp4) |
| [External text link](../../examples/link-1.svg) | [link-1.cc](../../examples/link-1.cc) | “LA” links to the Los Angeles Times. |
| [Local text link](../../examples/link-2.svg) | [link-2.cc](../../examples/link-2.cc) | “place where it happened” opens the bundled photograph. |
| [Preload and linked circle](../../examples/link-3.svg) | [link-3-preload.cc](../../examples/link-3-preload.cc) | The source emits a preload relation. Select the red circle to open the photograph. |
| [Object in a foreign object](../../examples/object-1.svg) | [object-1.cc](../../examples/object-1.cc) | An XHTML object embeds the JPEG at the page center. |
| [Rectangle title](../../examples/rectangle-title.svg) | [rectangle-title.cc](../../examples/rectangle-title.cc) | Pause the pointer over the rectangle to read its title. |
| [Circle title](../../examples/circle-title.svg) | [circle-title.cc](../../examples/circle-title.cc) | Pause over the circle for the same title on a different shape. |
| [Image tooltip](../../examples/circle-title-image-1.svg) | [circle-title-image-1.cc](../../examples/circle-title-image-1.cc) | Enter and leave the circle to show and hide the photograph. |
| [Nested SVG tooltip](../../examples/circle-title-image-nested.svg) | [circle-title-image-nested.cc](../../examples/circle-title-image-nested.cc) | The circle and its image tooltip live inside a centered inner SVG. |

To regenerate one drawing from the source checkout, compile it with a C++20
compiler and run it in a directory with the matching media. These commands
leave a standalone `video-1.svg` in the printed directory.

```sh
review=$(mktemp -d)
c++ -std=c++20 -Isrc examples/video-1.cc -o "$review/video-1"
ln -s "$PWD/examples/image" "$review/image"
(cd "$review" && ./video-1)
echo "$review/video-1.svg"
```
