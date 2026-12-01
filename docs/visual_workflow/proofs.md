# Visual workflow — proofs and review surfaces

Choose a proof that answers the design question at its intended size.

| Design question | Proof and acceptance |
| --- | --- |
| Which engraving and ink treatment survives on paper? | Compare the Anniversary Stage 7 pair at 100% and inspect the current printer, media settings and nozzle check. The separate P9000 low-ink chart records swatches for that printer. [Anniversary proof and queue diagnosis](../development/sessions/20261122.guilloche_anniversary_24_stage_7.md#current-proof-set) · [P9000 swatches](../development/20261108_epson_9000_low_ink_gamut.md) |
| What changes when lettering turns on the wall? | Compare the upright and CCW90 noon proofs at a 100 mm cap height. [Shadow-type specimens and print scale](tool_shadow_type.md#choose-a-font) |
| Does a projection grid fit the installed throw? | Use the accepted 3 × 3 m or 2 × 2 m plate and its 1920 × 1080 loop, then measure the green border on the wall. [MSP grid and installation procedure](../development/sessions/20261108.projection_grid_msp_3x3_metric.md#calibration-and-playback-plan) |
| Do captions, folds and page order survive export? | Inspect the print interior at actual size, render the facing pages together and open the reflowable EPUB in a reader. [Publication review](tool_publication.md) |

## Screen and portal reviews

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
