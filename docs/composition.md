# Combinatorics & Composition

Place a rosette in the middle of a sheet. Move it left. The rosette still
has eight lobes, but the largest shape on the page may now be the space
on its right. What could go there? A second rosette, a line of type, a
field of much finer marks, or nothing at all.

**Combinatorics** gives us alternatives by choosing what to repeat, what
to vary and in what order. **Composition** begins with the relationships
we want to see. The same two forms can read as a pair, as figure and
ground, or as a single unit in a much larger pattern.

[Anniversary 24](#anniversary-24) · [Try the arrangements and edit the syntax](composition-studies.md)

## One form in a field

Choose the boundary first. It might be the edge of a sheet, the opening in
a frame or the trim of a single card. Locate the form by a point that
matters to it, such as the eye in a portrait or the center of a spiral.
Express its size as a fraction of the field and compare the four margins.

A circle 40 units across at the center of a 100-unit square leaves 30 on
each side. Move its center to (30, 50). The left and right gaps become
10 and 50. Double the diameter there and the left edge cuts through the
circle. The same position now suggests a form continuing beyond the page.

Look inside the form as well. The opening in a ring and the paper outside
it are both **negative space**. The width and continuity of the intervening
ink determine whether the opening reads as a separate shape.

| Eight rings | Sixteen rings | Sixteen rings with unequal lobes |
| --- | --- | --- |
| ![Eight lightly spaced contours enclosing an eight-lobed opening](generative_patterns/guilloche-enrichment/rasters/320/contour-regular-sparse.png) | ![Closely spaced contours darken the same eight-lobed band](generative_patterns/guilloche-enrichment/rasters/320/contour-regular-dense.png) | ![Unequal lobes change the opening and the shape of the outer margins](generative_patterns/guilloche-enrichment/rasters/320/contour-asymmetric-dense.png) |

The first change doubles the ring count and halves the spacing. The band
gets darker at almost the same size. The second keeps the density settings
and changes the outline. All three centers are at (160, 160). A centered
form can distribute its weight unevenly.

## Repeating a form

Decide what a copy must preserve. Two identical shapes can face the same
way, face one another or turn about a third point. A directional form
such as a leaf makes the difference easy to see.

| Pair | Ring | Grid | Vertical shifts |
| --- | --- | --- | --- |
| ![Two equal contours on a common axis](composition/pair.png) | ![Six turned contours enclose a circular space](composition/ring.png) | ![Two rows of three equally spaced contours](composition/grid.png) | ![The same six contours with independent vertical shifts](composition/jitter.png) |

| Rule | How to place the next copy | What to look for |
| --- | --- | --- |
| Translation | Move the same distance in the same direction. Add a second direction for a grid. | Read the gaps as a second pattern. The edges decide where the run begins and ends. |
| Reflection | Put the copy the same distance across an axis and reverse its handedness. | Two leaves can enclose a space between their tips. Moving a leaf across without flipping it gives a different pair. |
| Rotation | Turn both the position and the form by a fraction of a turn about a common point. | Six steps of 60° close a ring. Keeping all six leaves upright preserves the spacing but changes the symmetry. |
| Glide reflection | Reflect across a line and shift along it by half a repeat. | Alternating leaves on opposite sides of a stem return to the original side after two steps. |

Name the part that has the symmetry. In the [Dutch panel](generative_patterns/guilloche.md#stage-6--rectified-dutch-security-panel),
`radial-transposition` turns a pair of connectors and rosettes through 60°
and 120° to occupy six positions. The cartouche stays upright. The six
positions describe the ornament, while the lettering gives the page a top.

**Deliberate asymmetry** singles out a relationship. Leave one interval
empty, shrink one member of a pair or let one stem cross the border. The
regular neighbors make the departure visible. A smaller, darker form well
away from the center can balance a large pale one close to it.

**Randomness** is a way of choosing variations. Set the permitted range
and decide which choices travel together. For a mirrored hedge, draw a
random height once per pair and reflect it. Draw once per plant and the
two sides can diverge. Save the seed and the resulting placements so a
promising accident can become the starting point for revision.

## Combining forms

Give each form a job. A band can connect two portraits, pass behind them
or cut the field into two parts. Describe the second form relative to the
first, then decide which relationships survive when you repeat the pair.

- **Position and scale.** Place a small disk one radius below the center of
  a large one. If the large disk grows, should the offset grow with it?
  With a fixed offset the centers stay the same distance apart. With a
  proportional offset the small disk follows the changing radius.
- **Interval and order.** Bring two edges from separation to contact to
  overlap. The gap disappears, then a new intersection appears. Decide
  which line continues through it. In a [routed braid](generative_patterns/guilloche-expanded-field.md#routed-braid)
  the interrupted line tells us which cord goes under.
- **Shared symmetry.** A fourfold and a sixfold figure with the same center
  both return after half a turn. Move one center and that common rotation
  generally disappears. In the [Dutch medallion](generative_patterns/guilloche.md#stage-7--scalloped-medallion-and-scroll-frame),
  `fractured-seal` moves twelve sectors apart while the `50` stays in
  register. The gaps change the rhythm around a stable figure.

| [Hexagonal Spore](generative_patterns/guilloche-enrichment/json/botanical-wild-05-hexagonal-spore.json) | [Serpentine Frieze](generative_patterns/guilloche-enrichment/json/botanical-wild-06-serpentine-frieze.json) | [Orbital Herbarium](generative_patterns/guilloche-enrichment/json/botanical-wild-09-orbital-herbarium.json) |
| --- | --- | --- |
| ![Plants around two lobed bands on a dark ground](generative_patterns/guilloche-enrichment/rasters/320/botanical-wild-05-hexagonal-spore.png) | ![Plants above and below a horizontal run of loops](generative_patterns/guilloche-enrichment/rasters/320/botanical-wild-06-serpentine-frieze.png) | ![Intersecting diagonals with foliage concentrated at the foot](generative_patterns/guilloche-enrichment/rasters/320/botanical-wild-09-orbital-herbarium.png) |
| Follow the plants around a center. | Read the plants as two edges of a strip. | Cover the lower cluster and watch the balance shift. |

### Notan and space

**Notan** is the arrangement of light and dark shapes. Try [Arthur Wesley
Dow’s two-value exercise](https://www.gutenberg.org/files/45410/45410-h/45410-h.html).
Reduce the composition to a thumbnail and draw just the light and dark
masses. Keep the spaces between forms. Where do separate marks join into
one shape? Does the eye still find the opening or the face?

Closer lines, heavier strokes and overlapping fields can all darken an
area. If a band closes up behind a word, moving the word may destroy an
alignment. Try opening the band instead. In the [paper reserve](generative_patterns/guilloche-expanded-field.md#spatial-ink-and-paper),
cutting a circle through one ink reveals another mesh. Cutting through
both exposes the ground. A quiet area can be dark, too. The
[holiday cards](development/sessions/20261114.dk_2026_holiday_v3.md#composition-system)
use an off-center photograph, an opposing mass and a clear corner for type.

## Anniversary 24

The unit changed during the work. First it was a portrait, then a note,
then a whole sheet. Each change made a different comparison possible.

**Which marks survive at note size?** The [portrait trials](development/sessions/20261121.guilloche_anniversary_24_stage_5_photo.md#study-plan)
compared line engraving, stippling and a hybrid for each of four photographs.
The vignettes had the same height limit. In the 2022 photograph a raised
object used some of that height, so the faces came out smaller. Equal
bounding boxes can give the subject unequal emphasis.

**What belongs together on a note?** The [first integrations](development/sessions/20261121.guilloche_anniversary_24_stage_6_photo.md#digital-proofs)
changed the portrait ink inside existing reserves. Then v6.1 centered the
whole 2022 vignette, framed it with a roulette curve, placed two lobed
cartouches on opposite corners and faded a horizontal band beneath the
portrait. In v6.2 four portraits crossed with three arrangements gave
twelve notes. Read across a row to hold the portrait fixed. Read down
a column to hold the arrangement fixed.

**What happens between notes?** The [hand edit](development/sessions/20261122.guilloche_anniversary_24_stage_7.md#composition-comparison)
carried sashes and lettering across the gutters. Open cream in the first
column and dark fields elsewhere established a sheet-wide notan. The
repeated `24` became a pattern in its own right. The companion sheet
dropped the portraits and kept the off-center placements, overlaps and
gestures across the cuts.

**What did revision preserve?** Read `R2C2` as row two, column two.
In that cell each of six radiates has a pattern of eccentric rings
offset to the right and down. The pair is asymmetric. The pairs repeat in
a regular three-by-two grid. Other cells in the [companion revision](development/sessions/20261122.guilloche_anniversary_24_stage_7.md)
show three different ways to edit a repeat.

| Cell | Held fixed | Revised in v7.1 |
| --- | --- | --- |
| R2C3 | Six colored cells | Center each sunflower triptych in its cell and restore equal horizontal and vertical scaling. |
| R3C2 | Nine papyrus positions and angles | Reduce the clumps to 75% of the previous scale. Distribute 48 stalks in groups of 3, 1, 6, 4, 10, 2, 8, 5 and 9. |
| R4C1 | The coral area at the left | Reduce each coral to 66% and build six rows of three. Change the hue by row. |

The [finished digital pair](development/sessions/20261122.guilloche_anniversary_24_stage_7.md#current-proof-set)
is the v7.0 Normal-blend front and the v7.1 guilloche companion. Each has
twelve editable cells on a 22 × 17 inch sheet. The [print workflow](visual_workflow/tool_portrait_print.md#edition-map)
tracks the separate paper proof.

## Extending a composition

Write down the relationship before making the next version. For example,
“Keep the six centers and the size of each radiate. Reverse the offset of
the rings in alternate columns. Does the middle column now hold the eye?”
Then compare the two at the size of a cell and again at the size of the
sheet. Keep the change if it works at the scale that matters.

| Same offset in every cell | Reversed horizontal offset in the middle column |
| --- | --- |
| ![Six lobed contours with eccentric rings at lower right](composition/offset.png) | ![Eccentric rings move left in the middle column, pairing the first two columns](composition/alternate.png) |

These [new studies](composition-studies.md#place-one-form-and-repeat-it)
substitute a lobed contour for the radiate. Compare the dark intersections
in the first two columns and the open interval before the third.

[Run the placement studies](composition-studies.md) · [Compare form and composition books](development/examples-workflows.md#what-each-workflow-checks) · [Generative patterns](generative_patterns.md)
