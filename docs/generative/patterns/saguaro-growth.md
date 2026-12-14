# Saguaro growth study

[Manual](../../../index.md) › [Patterns](index.md)

A young saguaro grows as a single column. When an arm emerges, the trunk keeps
growing above its attachment. The two izzi saguaro forms share this construction.
`botanical-saguaro` draws the pleated surfaces in color. `organic-saguaro`
draws their contours and ribs in ink, breaking each line where a nearer arm
covers it. The illustrated range is **30 to 300 years**.

<a id="from-seedling-to-old-age"></a>

## From 30 to 300 years

![Six views of an ordinary Saguaro at ages 30, 50, 70, 86, 150 and 300. An inset enlarges the 30-year column 2.5 times.](saguaro-growth/lifespan.png)

All six plants share a seed, scale and ground line. The young column at 30
is still small beside the solitary pole at 50. At 70 the first buds appear.
At 86 their elbows turn upwards. The plant at 150 has younger arms higher on
the trunk. At 300 its six arms have lengthened and the base shows dark
fissures. The separate Old Granddaddy specimen illustrates a much larger arm
count at the same final age.

Saguaro National Park reports a typical height of 7–12 feet at age 50.
First branches usually appear at 50–70 years in the park and can take up to
100 years in drier areas. Some plants remain single columns throughout life.
The number and positions of the arms in the plate are drawing choices.
[NPS growth account](https://www.nps.gov/sagu/learn/nature/how-saguaros-grow.htm) · [NPS illustrated age and height comparison](https://www.nps.gov/sagu/learn/nature/the-changing-saguaro-population-in-saguaro-national-park.htm) · [USDA Forest Service species review](https://research.fs.usda.gov/feis/species-reviews/cargig)

## Ordinary and cristate crowns

![Paired ordinary and cristate saguaros at ages 30, 90, 150, 225 and 300. Enlarged tips distinguish the young columns.](saguaro-growth/adult-crowns.png)

Read down a column to compare two plants at the same age. The ordinary ribs
converge on a rounded point. In the cristate specimen the ribs turn outward,
divide visually into finer pleats and follow a wavy growing edge. The arm
junctions occupy the same places in both rows. At 30 the cristate plant already
has a fan on its single column. At 150 ordinary arms grow below the fan, as
they do in the park’s Javelina Picnic Area photographs. Each row uses the same
six-arm limit and the same drawing scale. The two 30-year tips are enlarged
fourfold in their insets. [NPS photographs of cristate saguaros](https://www.nps.gov/sagu/learn/nature/the-crested-saguaro.htm).

![The detailed nine-culm papyrus and full-flower cannabis beside enlarged color and engraved views of one Saguaro crest.](saguaro-growth/botanical-details.png)

The two drawing references at left are the photograph-based native forms.
In the nine-culm papyrus, fine rays emerge from individual umbels and bend
under their own weight. In full-flower cannabis, petioles and flowering shoots
join identifiable stem nodes. The Saguaro crest uses the same attention to
attachment. Each fine fold follows the expanding surface from the neck to
the rim in both color and engraving. The Park Service leaves the biological
cause of cresting open. The drawing control selects the observed shape.
[Detailed papyrus recipe](guilloche-enrichment/json/papyrus-9-culms-detail.json) ·
[Full-flower cannabis recipe](guilloche-enrichment/json/cannabis-full-flower-detail.json) ·
[Editable cristate engraving](../../../examples/generative/saguaro-growth/cristate.json) ·
[NPS Garwood Trail crest photograph](https://www.nps.gov/sagu/learn/nature/images/garwood_1.jpg).

## Old Granddaddy

![A 300-year-old Saguaro with 52 arms in color and engraving. A third panel enlarges the crowded lower forks.](saguaro-growth/old-granddaddy.png)

The 1991 photograph of Old Granddaddy shows a thick basal trunk, a cluster of
low forks and upright columns of unequal height. In December 1992, park staff
described the plant as about 300 years old and counted approximately **45 mature
arms**. A later National Parks Conservation Association account reports **52
arms**. The color and ink studies use the latter count. The photograph guides
the silhouette. The branch positions, years of emergence and dark fissures
at the base are drawing choices. [1991 photograph](https://www.summitpost.org/desertscape-dream-daddy/466291) ·
[NPS field report](https://npshistory.com/morningreport/1992/12-08.htm) ·
[National Parks Conservation Association](https://www.npca.org/articles/3333-a-thorny-question).

The example has 14 arms attached to the trunk and 38 attached to older arms.
A secondary bud keeps the height where it emerged as its parent lengthens.
Several tips overlap in this projection. The growth model counts each arm
once, and the engraving hides the lines behind nearer branches. The specimen
has an ordinary crown. Setting `crested` to `true` keeps the same 52 arms.
For a 300-year-old single column, set `first_arm_age_years` to `null` in a scene.
[Editable Old Granddaddy color recipe](../../../examples/generative/saguaro-growth/old-granddaddy.json).

## Sixteen years at one crown

Doris Evans photographed the same saguaro at Tucson Audubon’s Mason Center
each November from 2006 through 2022. In 2006 the first visible arms are
little buttons. In 2007 and 2008 several plump, ribbed buds are distinguishable
on the two sides of the trunk. Their unequal elbows turn upward and lengthen.
By 2022 the older attachment sites still sit below the growing apex. The
chart establishes 16 elapsed years but gives no germination date. The plate
uses age 70 for the first frame and 86 for the last. [Doris Evans’s original photo sequence](https://tucsonbirds.org/wp-content/uploads/2023/01/saguaro-growth-chart_Doris-Evans-scaled.jpg).

![Seventeen modeled November views from 2006 through 2022 show the same buds thickening, curving upward and lengthening. The last cell repeats 2022 as an engraving.](saguaro-growth/arm-sequence.png)

All 17 color views use one seed and the same crop. Watch the front right arm,
which starts below the others. Its tip rises while the base stays at the
same height. The last cell renders the same four arms in ink. Changing the
seed varies the lean and the reach of individual arms while preserving their
identity from year to year.

The November views follow the stems and arms that persist between seasons.
Flowering follows a different schedule. The park reports that saguaros can
start flowering around ages 35–65 and continue reproducing for more than a
century. [NPS on reproductive age](https://www.nps.gov/sagu/learn/nature/the-changing-saguaro-population-in-saguaro-national-park.htm).

## Same age, different branching histories

![Three engraved saguaros at age 95. The first has established arms, the second has new buds and the third has a bare trunk.](saguaro-growth/arm-onset.svg)

All three plants are 95 years old and use the same seed. Only the first-arm
age changes. From left to right it is 70, 95 and `null`. The arm positions
and lengths use time elapsed since budding, while the trunks are the same
height. [Editable three-plant scene](../../../examples/generative/saguaro-growth/arm-onset.json).

## Draw a specimen

| Control | Effect |
| --- | --- |
| `age_years` | Plant age from 30 through 300 years, including both endpoints. Intermediate values such as `72.5` work in scene JSON and C++. Omitting the growth settings selects the original saguaro drawing. |
| `first_arm_age_years` | Age at first visible buds, from 1 through 300. Defaults to 70 when plant age is set. A later onset delays branching. Use `null` in scene JSON or `std::nullopt` in C++ for a lifelong single column. |
| `max_arms` | Lifetime limit from 0 through 52, including branches on arms. Defaults to 6. Buds appear in successive cohorts, so a young plant can have fewer arms than its limit. |
| `crested` | `true` forms a pleated fan at the growing tip of the trunk, including on an unbranched plant. Defaults to `false`. |
| `seed` | Keep the seed fixed to follow one plant across ages. |

In an editable scene, this geometry draws a 300-year-old crested column
that never put out an arm.

```json
{"id": "cristate-column", "kind": "organic_field", "preset": "saguaro",
 "age_years": 300, "first_arm_age_years": null, "crested": true}
```

Both native catalog forms accept whole-year ages from 30 to 300 and default
to 150. Their age studies show 30, 50, 70, 86, 150, 225 and 300 years. The
crown comparison holds age at 150, and the arm-limit comparison holds it at 300.
The two original review recipes show the same plant at 86.
[Color recipe](../../../examples/generative/saguaro-growth/botanical.json)
and [engraved recipe](../../../examples/generative/saguaro-growth/engraved.json).

```cpp
namespace g = izzi::guilloche;
g::organic_spec plant;
plant.preset = g::organic_preset::saguaro;
plant.saguaro = g::saguaro_growth{86, 70.0};
plant.seed = 116;
auto cactus = g::make_organic({160, 160}, plant);
```

The detailed C++ recipe accepts the same `saguaro_growth` value on
`g::meta::recipe::saguaro` with `id = "saguaro-detail"`.
For the old-growth study, use `g::saguaro_growth{300, 70.0, 52, false}`.
[C++ growth parameters](https://bdekoz.github.io/izzi.public/docs/html/structizzi_1_1guilloche_1_1saguaro__growth.html).

To reproduce the plates and render the editable scene, run from the repository root.

```sh
make configure
cmake --build build/cmake --parallel 2 --target izzi_review_native izzi_guilloche_expanded_field
python3 scripts/review-saguaro-growth.py --output build/saguaro-growth
build/cmake/izzi_guilloche_expanded_field examples/generative/saguaro-growth/arm-onset.json \
    build/saguaro-growth/arm-onset.svg build/saguaro-growth/arm-onset.resolved.json
```
