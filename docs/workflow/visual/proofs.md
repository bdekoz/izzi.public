# Visual workflow — proofs and review surfaces

[Manual](../../../index.md) › [Workflows](../index.md) › [Visual](index.md)

| Design question | Where to get the proof | What the review established |
| --- | --- | --- |
| Which engraving and ink survive on paper? | **Production host, rizal.** The Stage 7 directory holds the v7.0 front, v7.1 wild sheet and Epson 3880 Letter control. | Earlier jobs 941–943 printed faint. Both current PDFs measure 22 × 17 inches. Stock, nozzle condition, density and minimum surviving line for this pair still need a paper proof. [Masters, checksums and print settings](../../development/sessions/20261122.guilloche_anniversary_24_stage_7.md#current-proof-set) |
| Do captions, folds and reading order survive export? | **Rebuild from the bundled sampler.** Run `make examples-publication-spread` with the publication dependencies and `EPUBCHECK_JAR`. | Both artwork spreads rejoin at the fold. The reader record covers the EPUB opened in Okular and the chapter at three Firefox viewport settings. Bound trim and target-device results are still open. [Sampler and output paths](../../../examples/publication/README.md#full-bleed-portrait-spread-example) · [Review observations](tool_publication.md#spread-sampler-proof) |
| What changes when lettering turns on the wall? | **Bundled.** Open the three noon SVG specimens for Outside, Incised and Incised-CCW90. | Compare the same letters at the same time of day. For a mounted proof, print at the specified 100 mm cap height and read the CCW90 line in its wall orientation. [Compare the noon shadows](tool_shadow_type.md#compare-the-noon-shadows) |
| Which edge-tension drawings were accepted? | **Bundled.** The approved sixteen-form contact sheet and its receipt are tracked. **Rebuild** the parameter plates and HTML study with `make edge-tension-study`. | The October 26 acceptance covers the baseline sheet. The eighty parameter plates have their own review status. [Reviewed sheet and study](../../generative/patterns/edge_tension.md) |
| Does a projection grid fit the installed throw? | **Rebuild from source.** `python3 scripts/render-projection-grid-msp.py` writes the 3 × 3 m and 2 × 2 m grid sets and their 1920 × 1080 loops. | Project the selected plate and measure the green border, diagonals and height at the installed lens position. [Build and verification](../../development/sessions/20261108.projection_grid_msp_3x3_metric.md#build-and-verification) · [Installation procedure](../../development/sessions/20261108.projection_grid_msp_3x3_metric.md#calibration-and-playback-plan) |

For the Epson P9000 Commercial Edition, choose from the
[41 swatches](epson-p9000.md#4-starter-colors-and-hue-grid) and follow the
[actual-size proof sequence](epson-p9000.md#7-proof-sequence-and-decision-record)
on Metallic Photo Paper Glossy. The P9000 study still needs a matching
profile and measured ink use. The 3880 results above apply to a separate queue.

## Screen and portal reviews

The portal hosts the screen review surfaces. The source checkout carries
the session records. The frozen full-length Here Lies Trouble media belongs
to the production on rizal. Its workflow identifies the inputs needed for
replay. [Episode and replay evidence](tool_moss_local.md)

- Scope pages: `proofs.html`, `style.html`, `location.html` on
  situationshipin.space, with the shared `assets/css/review.css` and
  `assets/js/review.js` (local draft storage, download JSON, GitHub issue).
- Per-artifact review pages: `review/…-filmstrip/` and `review/…-proxy/`
  directories with `index.html` + `manifest.json`, media under
  `review/media/…`.
- Current review decisions belong to the selected production's receipts and
  dated session record; portal feedback may also be recorded as GitHub issues
  (`bdekoz/situationshipin.space`). The August dyad evidence was relocated to
  the ignored local archive
  `examples.rizal/local-objects/legacy/izzi-docs-training-conversion-2026-08-12/dyads/`.

The recorded archive root was absent during the November 14 documentation
review; these historical receipts are not distributed with this checkout.
