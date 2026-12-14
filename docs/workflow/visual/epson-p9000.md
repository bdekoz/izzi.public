# Proofing color on the Epson P9000 Commercial Edition

[Manual](../../../index.md) › [Workflows](../index.md) › [Visual](index.md)

<a id="epson-p9000-commercial-edition-low-ink-colors-and-gamut-notes"></a>

Compare the same artwork crop at its final size on **Epson Metallic Photo
Paper Glossy**. Use the 44-inch SureColor P9000 Commercial Edition with
violet ink and Photo Black. Leave a patch of paper exposed so you can judge
the contrast of fine lines, type and pale fills against the actual stock.

1. Choose a [starter color](#exact-starter-colors) or a hue from the
   [36-color grid](#complete-hue-grid). The [color guide](../../generative/colors/index.md#bands-tints-and-swatches)
   covers swatches and tints in SVG.
2. Pick a [pair to test](#6-color-combinations-to-test-first) and include
   the neutral control. Record the [printer settings](#2-what-printer-data-would-help).
3. Follow the [proof sequence](#7-proof-sequence-and-decision-record) and
   save the result with the [print edition](tool_portrait_print.md#edition-map).

The November 8, 2026 study sought to conserve **Cyan (C)** and **Vivid
Magenta (VM)**. The 41 RGB values are candidates. A matching ICC output
profile helps assess appearance. Ranking the colors by ink use requires
channel data from the driver or RIP, or a controlled printing test.

## 1. Confirmed target and available ink

Select the profile for the [P9000 Commercial Edition (SCP9000CE)](https://epson.com/For-Work/Printers/Large-Format/Epson-SureColor-P9000-Commercial-Edition-Printer/p/SCP9000CE).
Its UltraChrome HDX configuration uses violet in place of the Standard
Edition's Light Light Black. Earlier references to a Stylus Pro 9000 and
the 17-inch P900 were corrected when the printer was identified.

**Cartridge inventory reported on November 8, 2026.** Check the levels
again before choosing the test patches for a new run.

| Cartridge | User-reported state | Consequence for the investigation |
| --- | --- | --- |
| Cyan, C | Low | Minimize its consumption; no percentage or remaining volume supplied. |
| Vivid Magenta, VM | Low | Minimize its consumption independently of VLM. |
| Photo Black, PK | Among the most available | Relevant black for the confirmed glossy stock. |
| Matte Black, MK | Among the most available | Record it, but keep the black mode appropriate to the stock. |
| Vivid Light Magenta, VLM | Among the most available | Keep pale warm/lilac candidates in the proof; actual VM/VLM separation remains unknown. |
| Light Black, LK | Among the most available | Include neutral linework and gray ramps as controls. |
| Light Cyan, LC | Among the most available | Keep pale azure/blue candidates in the proof; actual C/LC separation remains unknown. |
| Yellow, Orange, Green | Not specified | Check levels before treating warm or green colors as cheap. |
| Violet | Present; amount not specified | Include light cobalt/violet comparisons, without assuming abundant violet. |

C and LC are separate cartridges, as are VM and VLM. “Low cyan/magenta” must
not erase the reported availability of their light counterparts. The fact
that a light ink is plentiful does not establish that the installed driver
will substitute it for a low full-strength ink.

The paper is specifically **Epson Metallic Photo Paper Glossy**, not Metallic
Photo Paper Luster or an unidentified metallic stock. Epson lists it among
the P9000 family's **Photo Black** media. Use its matching media configuration
and PK profile; the available MK cartridge is not a reason to choose a matte
paper setting. [Epson P-series User's Guide, p. 156](https://files.support.epson.com/docid/cpd5/cpd50227.pdf#page=156)

In these designs, an RGB `#FFFFFF` region is intended to leave the **metallic
paper base unprinted**. Its physical appearance is not the white of an ordinary screen
preview. Compare color and contrast under consistent illumination and viewing
angles. Epson's [paper description and profile instructions](https://epson.com/For-Work/Paper/Pro-Imaging/Metallic-Photo-Paper-Glossy/m/S045590)
identify the metallic glossy finish and direct users to printer-specific ICC
downloads. Record the loaded sheet or roll size for each proof.

## 2. What printer data would help?

| Data to retain | What it establishes | What it does not establish |
| --- | --- | --- |
| Matching `.icc` / `.icm` output profile | Characterized color response for its printer/media/mode; useful for soft proofing and comparing colors. | Current cartridge levels or, for an ordinary RGB printer profile, physical C/LC/VM/VLM/V channel quantities. |
| Queue PPD, current options and available options | Configured model, filter/driver, media, resolution, color options and possible profile selectors. | That an application's per-job settings used those defaults, or that a selected driver matches the physical printer. |
| IPP supply/status attributes, or a dated control-panel record | Reported cartridge names/levels, warnings and printer identity where supplied. | Ink required by each proposed RGB color; level bars are not a separation model. |
| RIP media preset, ink limits, separation or per-channel job estimate, if available | Which physical channels the actual production path uses for a swatch/job. | Measured appearance unless paired with the corresponding profile/proof. |
| Measured test-chart data, such as CGATS/`.ti3`, with its settings | Observed color response and a basis for characterization. | A reliable current characterization after changing media, ink mode or separation settings. |

ICC files normally come from the driver/media installation or a profiling
workflow; do not assume the printer can export its own complete ICC profile.
An IPP `printer-icc-profiles` attribute, when provided, may advertise profile
URIs. A colord entry named `RGB` or `Gray` with no actual profile filename is
not by itself a paper-specific characterization file.

For this job, request **P9000 Commercial Edition / violet + Epson Metallic
Photo Paper Glossy + Photo Black + the actual quality/resolution and driver**.
Epson's [P9000 Commercial Edition support page](https://epson.com/Support/Printers/Single-Function-Inkjet-Printers/SureColor-Series/Epson-SureColor-P9000-Commercial-Edition/s/SPT_SCP9000CE)
has an ICC Profiles section. Prefer the profile used by the working print
setup. Verify the media, ink set and print mode before substituting a download.

## 3. Retrieve the evidence on Fedora 44

Run these checks on the computer or print server that manages the P9000.

<a id="what-was-checked-on-this-host"></a>

### Fedora host inspection on November 8, 2026

The inspection found Fedora Linux **44 MATE-Compiz**, CUPS **2.4.19**,
colord **1.4.8**, system-config-printer **1.5.18**, and Gutenprint **5.3.5**.
`lpstat`, `lpoptions`, `ipptool`, `colormgr`, `system-config-printer`,
`gnome-control-center` and `gcm-viewer` were installed.

CUPS was active. Its only queue was `EPSON-Epson-Stylus-Pro-3880`, also
identified as a 3880 by colord. The inspection found no P9000 queue or
matching profile. The [later Anniversary 3880 proofs](../../development/sessions/20261122.guilloche_anniversary_24_stage_7.md#current-proof-set)
belong to a separate print run.

### A. Fedora MATE / graphical inspection

Open **Print Settings** from the desktop, or run:

```sh
system-config-printer
```

Select the P9000 queue and open **Properties**. Record **Settings → Make and
Model**, its connection, **Printer Options** for paper/quality/ink configuration,
and **Job Options**. Inspect **Ink/Toner Levels** if the backend supplies it.
These tab names were checked in the installed Fedora 44 application. Also
record the actual application's print-dialog settings, since they can override
queue defaults. Inspect without applying changes.

The CUPS browser interface at [local printers](http://localhost:631/printers/)
can also show queue/model/status information when the web interface is enabled.
If it is disabled, use the commands below; enabling it is unnecessary for
collecting this evidence.

In a GNOME session, **Settings → Color** exposes assigned printer profiles;
`gnome-control-center color` opens that panel. GNOME distinguishes the default
profile from other profiles that may match particular media. The CLI below
works independently of the desktop and gives the actual profile filename.
[GNOME profile-assignment help](https://help.gnome.org/gnome-help/color-assignprofiles.html)

### B. CUPS queue options and PPD

Run from the Izzi repository, replacing the queue placeholder with an existing
P9000 queue name. Set `epson_server` to the CUPS server hostname if it is remote
(the examples use the standard port). These commands read configuration and
write local evidence files; they do not submit a print job or change defaults.

```sh
epson_server='localhost'
lpstat -h "$epson_server" -p -d
lpstat -h "$epson_server" -v

epson_queue='REPLACE_WITH_ACTUAL_P9000_QUEUE'
epson_capture="$PWD/build/epson-low-ink-$(date +%Y%m%d-%H%M%S)"
mkdir -p "$epson_capture"

lpoptions -h "$epson_server" -p "$epson_queue" > "$epson_capture/options-current.txt"
lpoptions -h "$epson_server" -p "$epson_queue" -l > "$epson_capture/options-supported.txt"

curl --fail --location \
  "http://${epson_server}:631/printers/${epson_queue}.ppd" \
  --output "$epson_capture/queue.ppd"
```

`lpoptions` without `-o`, `-r` or `-d` reports options; `-l` includes available
choices and selected defaults. Keep both outputs. [OpenPrinting lpoptions reference](https://openprinting.github.io/cups/doc/man-lpoptions.html)

On the local CUPS server, `/etc/cups/ppd/QUEUE.ppd` is another source for a
PPD-based queue if permissions allow reading it. Some driverless or remote
setups will not expose a PPD; keep their IPP/options data instead. Inspect the
retrieved PPD, if present:

```sh
rg -n '^\*(NickName|ModelName|Product|cupsFilter|cupsICCProfile|cupsICCQualifier|Default)' \
  "$epson_capture/queue.ppd"
```

`cupsICCProfile` may name an ICC file selected by color model, media and
resolution; `cupsICCQualifier` can redefine those selectors. Relative profile
filenames in this PPD convention are relative to `/usr/share/cups/profiles`.
The PPD is a description of the queue's printing path, not a current ink-cost
table. [CUPS PPD color-profile extensions](https://www.cups.org/doc/spec-ppd.html#cupsICCProfile)

### C. Read cartridge and profile attributes through IPP

```sh
ipptool -tv -T 15 \
  "ipp://${epson_server}:631/printers/${epson_queue}" \
  /usr/share/cups/ipptool/get-printer-attributes.test \
  > "$epson_capture/printer-attributes.txt" 2>&1

rg -n -i 'printer-make-and-model|printer-state|marker-|printer-supply|printer-icc|media-|resolution|print-color' \
  "$epson_capture/printer-attributes.txt"
```

This uses `Get-Printer-Attributes`, not a print operation. Keep the full
response and any test failure message: the bundled test also checks for
attributes that an older device may omit. An unavailable attribute is not
proof that a cartridge is full or that no profile exists. If the printer
advertises a direct IPP endpoint, it can be queried separately; do not assume
a `socket://` connection is an IPP URL. [CUPS ipptool reference](https://www.cups.org/doc/man-ipptool.html)

Keep `marker-names`, `marker-colors`, `marker-levels`, `marker-types` and
`marker-message` together, preserving their order. CUPS defines 0–100 as
percentages; -1 means unavailable, -2 unknown, and -3 unknown/not at capacity.
Those negative values are not ink percentages. Supply reporting depends on
the backend/device and may be absent or stale; compare it with a dated printer
panel record. [OpenPrinting supply reporting](https://openprinting.github.io/cups/doc/api-filter.html)

### D. Locate and copy the actual ICC file

These commands query **local colord**, even if `epson_server` above is remote.
Run them on the host managing the production profiles:

```sh
colormgr get-devices-by-kind printer > "$epson_capture/colord-printers.txt"
colormgr get-profiles > "$epson_capture/colord-profiles.txt"

epson_color_device='REPLACE_WITH_P9000_DEVICE_ID'
colormgr device-get-default-profile "$epson_color_device" \
  > "$epson_capture/colord-default-profile.txt"

epson_profile_id='REPLACE_WITH_MATCHING_PROFILE_ID'
colormgr find-profile "$epson_profile_id" > "$epson_capture/colord-selected-profile.txt"
```

Read the selected profile's **Filename**, title, device kind and qualifiers.
Choose the profile for the actual media/mode; the default alone may not be
the one selected for this job. Copy the file at that reported path:

```sh
epson_icc='/absolute/path/from/the/profile/Filename.icc'
cp -- "$epson_icc" "$epson_capture/"
sha256sum "$epson_icc" > "$epson_capture/icc-sha256.txt"
gcm-viewer --file "$epson_icc"
```

`gcm-viewer` is an optional inspection step. Colord IDs and object paths are
metadata references, not file paths. If there is no filename, record that
result instead of creating an empty `.icc` file. Additional accessible profile
locations can be inspected with:

```sh
rg --files "$HOME/.local/share/icc" "$HOME/.color/icc" \
  /usr/share/color/icc /usr/share/cups/profiles /var/lib/colord/icc \
  2>/dev/null | rg -i '\.(icc|icm)$'
```

Keep the profile together with the PPD/options and application settings.
Merely installing or assigning an ICC profile does not establish that the
actual print application/filter used it. [Colord command-line reference](https://www.freedesktop.org/software/colord/using.html)

<a id="4-reconstructing-the-web-discussion-from-its-pdf"></a>

## 4. Starter colors and hue grid

The tables reproduce all 41 swatches from `epson_p9000_low_ink_color_chart.pdf`.
Use the RGB values below to recreate the chart without the original PDF.

The PDF is one landscape Letter page, **792 × 612 pt**, with five starter
swatches and a twelve-hue, three-tone grid. Its working condition is P9000
with C and VM low. It favors small pale tests, thin marks and exposed paper,
and labels hue families by qualitative expected demand. It supplies neither
an ICC characterization nor measured channel-usage data. Its statement that
orange/green inks may help is an estimate, not evidence of a C/VM-free recipe.

The chart predates the detailed cartridge inventory and paper selection.
Test the colors with the actual production settings.

### Exact starter colors

Values were read from PDF DeviceRGB `rg` fill operators, not sampled from a
screenshot. Convert each component with `floor(255 × component + 0.5)`; retain
the source decimal value when reproducing the chart.

| PDF starter swatch | Decimal RGB | 8-bit RGB | Hex |
| --- | --- | --- | --- |
| Paper white | `(1, 1, 1)` | `(255, 255, 255)` | `#FFFFFF` |
| Cream | `(1, .98, .87)` | `(255, 250, 222)` | `#FFFADE` |
| Pale yellow | `(1, 1, .72)` | `(255, 255, 184)` | `#FFFFB8` |
| Soft apricot | `(1, .9, .75)` | `(255, 230, 191)` | `#FFE6BF` |
| Pale green | `(.91, .98, .8)` | `(232, 250, 204)` | `#E8FACC` |

### Complete hue grid

The PDF's labels mean **F: prioritize pale trials**, **T: test with the profile**,
and **L: restrict large colored areas, especially saturated/dark ones**.
They are qualitative labels from the preliminary chart, not measured
printable/unprintable boundaries or guaranteed channel savings. An F does
not make a full saturated or dark fill inexpensive.

| Hue | Pale | Saturated | Dark | PDF label |
| --- | --- | --- | --- | --- |
| Red | `#FFCCCC` | `#FF0000` | `#660000` | L |
| Orange | `#FFE6CC` | `#FF8000` | `#663300` | T |
| Yellow | `#FFFFCC` | `#FFFF00` | `#666600` | F |
| Lime | `#E6FFCC` | `#80FF00` | `#336600` | T |
| Green | `#CCFFCC` | `#00FF00` | `#006600` | T |
| Teal | `#CCFFE6` | `#00FF80` | `#006633` | L |
| Cyan | `#CCFFFF` | `#00FFFF` | `#006666` | L |
| Azure | `#CCE6FF` | `#0080FF` | `#003366` | L |
| Blue | `#CCCCFF` | `#0000FF` | `#000066` | L |
| Violet | `#E6CCFF` | `#8000FF` | `#330066` | L |
| Magenta | `#FFCCFF` | `#FF00FF` | `#660066` | L |
| Rose | `#FFCCE6` | `#FF0080` | `#660033` | L |

The source grid uses saturated RGB triples in hue order
`(1,0,0)`, `(1,.5,0)`, `(1,1,0)`, `(.5,1,0)`, `(0,1,0)`, `(0,1,.5)`,
`(0,1,1)`, `(0,.5,1)`, `(0,0,1)`, `(.5,0,1)`, `(1,0,1)`, `(1,0,.5)`.
Its pale row is `.8 + .2 × saturated`; its dark row is `.4 × saturated`,
component by component. Those formulas reproduce the inspected operands;
they are chart construction, not an ink-mixing formula.

The anniversary project's **light peach** is Pale/Orange `#FFE6CC`, **lime**
is Pale/Lime `#E6FFCC`, **brown** is Dark/Orange `#663300`, and structural
**blue** is Dark/Azure `#003366`. **Light cobalt** is the project's name for
Pale/Blue `#CCCCFF`; it is not a separately labeled swatch in the PDF.
Compare it with Pale/Azure `#CCE6FF` and Pale/Violet `#E6CCFF` at equal areas.
Starter Pale Green differs from both Pale/Green and Pale/Lime; starter Pale
Yellow also differs from the hue-grid Pale/Yellow.

## 5. What the Cartofreako discussion contributes

The November 4, 2026 [MSP formulation note](#8-provenance-and-scope)
records metallic glossy paper, grays reportedly appearing light violet, a
preference for dark grounds, rejected earlier greens, and four approved
design pairs. Its historical printer/ink wording is “Stylus Pro 9000” and
low cyan/light magenta. The [November 8 inventory](#1-confirmed-target-and-available-ink)
identified low C and VM, with plentiful VLM, on the P9000 Commercial Edition.

| MSP pair | Ground RGB / hex | Foreground RGB / hex | Saved palette |
| --- | --- | --- | --- |
| Wine / amber | `(36,4,19)` / `#240413` | `(252,197,83)` / `#FCC553` | [Randoma11y](https://randoma11y.com/%23fcc553/%23240413) |
| Ultramarine / porcelain | `(25,63,184)` / `#193FB8` | `(245,234,231)` / `#F5EAE7` | [Randoma11y](https://randoma11y.com/%23193fb8/%23f5eae7) |
| Plum / ice blue | `(42,12,65)` / `#2A0C41` | `(115,222,249)` / `#73DEF9` | [Randoma11y](https://randoma11y.com/%2373def9/%232a0c41) |
| Midnight blue / champagne | `(1,4,52)` / `#010434` | `(234,215,132)` / `#EAD784` | [Randoma11y](https://randoma11y.com/%23ead784/%23010434) |

These are approved artwork palettes, not verified low-C/VM separations. Their
large dark grounds serve the earlier visual preference; compare a small
actual-size sample before adopting that coverage for the conservation goal.
The useful shared method is **the same artwork crop, at the same physical
scale, with explicit RGB labels and fixed print settings**.

Cartofreako's existing proof is `msp-4-ink-profile.20261104.svg/.png/.pdf`
under `output/msp-speculations-20261103/msp-speculation-5/`. It is a 44-inch ×
200 mm strip with four 10.5-inch panels, matching solid swatches, 12 pt
astronomy labels and 6 pt satellite labels. Its generator is
`scripts/build-msp-ink-profile.py` in that repository (`make msp-ink-profile`).
The name “ink-profile” denotes a comparison strip; the note reports completed
digital checks and no measured physical proof.

## 6. Color combinations to test first

Start with the neutral control, then compare a warm field with a cool one
at equal area. The November inventory motivated the light cobalt, pale azure
and pale violet trials. Check today's supply before repeating them.

| Trial | Ground / pale field | Main marks | Purpose |
| --- | --- | --- | --- |
| N — metallic neutral control | Exposed stock `#FFFFFF` | `#000000`, with `#333333` / `#777777` ramps | New controls for available PK/LK and the reported violet-gray cast; RGB gray/black is not proof of black-only ink. |
| P — peach / brown | `#FFE6CC`, small lime `#E6FFCC` accents | Brown `#663300`, fine blue `#003366` | Existing warm anniversary direction; keep the blue area small. |
| L — lime / brown | `#E6FFCC`, small peach accents | Brown `#663300` | Existing complementary trial; verify Yellow/Green levels and output. |
| C — light cobalt / brown | `#CCCCFF`, small peach accents | Brown `#663300` | User-preferred blue candidate; test the actual violet/LC/VLM/C/VM separation. |
| A — pale azure / charcoal | `#CCE6FF`, exposed metallic stock | `#333333` | Compare a lighter blue field with C at equal area and mark density. |
| V — pale violet or rose / charcoal | Separate `#E6CCFF` and `#FFCCE6` patches | `#333333` | Explore the available light magenta and installed violet without assuming zero VM. |
| Y — cream / brown | `#FFFADE`, then `#FFFFB8` comparison | `#663300` | PDF starter direction, conditional on actual Yellow supply and print appearance. |

The neutral hex values are new proof controls, not extracted PDF swatches.
P, L and C correspond to the existing anniversary recipes; A, V and N are
comparisons to add to a subsequent physical proof, not changes already made
to the delivered cards.

Pale colors and sparse marks are useful design levers, but a large pale field
can still consume substantial ink. Abundant LC/VLM motivates these trials;
the driver decides where to transition to C/VM. Do not estimate tank demand
from `1-R`, `1-G`, `1-B`, a generic RGB-to-CMYK conversion, or the visible
amount of blue in a preview. Brown, gray and black can also be composite
colors in the active printing path.

The stage 1 anniversary cards targeted at least **40% exposed paper** and
roughly **8–12% dark painted area**. Digital coverage measured 61.2–80.4%
exposed paper, with four front-face advisories at 12.2–13.2%
dark coverage. These are rendered-pixel proxies, not cartridge measurements.
The [anniversary session](../../development/sessions/20261108.guilloche_anniversary_24_stage_1.md) and
palette recipes
retain the exact project parameters.

## 7. Proof sequence and decision record

1. Capture the P9000 CE identity, available ink levels, matching profile and
   actual media/quality settings. Confirm PK for this paper and keep the
   color-management path consistent.
2. Check nozzle condition before judging the violet cast or banding. Epson
   distinguishes low ink from an expended cartridge; printing cannot continue
   with an expended cartridge until it is replaced. The palette work does not
   bypass that condition. [P-series Quick Reference, pp. 29 and 35–37](https://files.support.epson.com/docid/cpd5/cpd50157.pdf)
3. Print a compact, labeled proof at **100% / actual size** on the actual
   Metallic Photo Paper Glossy. Reuse one portrait/ornament crop for every
   comparison; add the neutral and cobalt/azure/violet/rose patches at equal
   area. Keep a blank paper patch in the same sheet.
4. Use the existing ink/type/engraving proof
   for D/G portraits at three pitches, native guilloche, 7.5–9 pt Atkinson
   text, script lettering and the line/gap ladder. It contains cobalt and
   azure; the new N/V trials above are not already present in that file.
5. Compare recognition, text contrast, fine-line survival, neutral cast and
   metallic appearance. Record viewing light/angle and elapsed drying time.
   Compare ink estimates only for identical area/settings and distinguish
   image-ink estimates from cleaning or black-switch consumption.
6. Select combinations based on the physical result. If the RIP provides
   physical-channel estimates, rank acceptable results by C and VM use.
   Otherwise retain a qualitative conservation hypothesis rather than
   inventing percentages or claiming a measured low-ink gamut.

Record the date, queue/driver, printer/ink set, all reported cartridge levels,
paper product and loaded size, PK mode, resolution/quality, ICC filename/hash,
rendering intent and black-point compensation if exposed, which component
manages color, proof file/hash, viewing conditions, observed result, and any
per-channel estimate or measurement.

The November study still lacks the P9000 queue, profile and settings,
remaining amounts for Y/O/G/V, and a controlled print comparison. The
[proofs and review guide](proofs.md) tracks the other print studies.

## 8. Provenance and scope

| Source | Use and access status |
| --- | --- |
| Cartofreako `docs/development/20261104_msp_duotone_low_ink_formulation.md` | Four original pairs, metallic-paper observations and actual-size proof method. |
| [User-linked web chat](https://chatgpt.com/g/g-p-6ac9e2516fa08191b8e414e56efcb3ac-art/c/6aed20a3-4634-83e8-b1ce-9f5fff7f9ffc) | Origin supplied by the user; conversation text inaccessible through web fetch. |
| `epson_p9000_low_ink_color_chart.pdf` | Visual inspection and extraction of PDF fill operators yielded the 41 swatches above. |
| User follow-ups on 2026-11-08 | Confirm 44-inch P9000 CE/violet, low C/VM, plentiful PK/MK/VLM/LK/LC, and Epson Metallic Photo Paper Glossy. |
| Anniversary assets | Implemented palettes, source-derived portraits, actual-size proof and digital checks. |
| Epson, OpenPrinting/CUPS, colord and GNOME references linked above | Primary references for model/ink/media behavior and data retrieval; installed Fedora tools supplied local version/UI evidence. |

The SHA-256 fingerprints identify the three source files used on November 8.

```text
epson_p9000_low_ink_color_chart.pdf
fb6d3a21a1be127527c48e847eb5d5754bd1a71b32451a1166693dc5601b5ccc

20261104_msp_duotone_low_ink_formulation.md
cd8e3c0c1b0f647ad656dcebc3caf78dc2715492d41b4ad614b469be95ac1590

examples.data/guilloche-anniversary-24/palettes.json
35452995fcd314aafc465f3364f6c5d65c63e5464f119692ba82237180e2e196
```
