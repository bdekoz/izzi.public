# Development notes

`docs/development/` holds exploration sessions, per-vertical plans and
artifacts, cross-cutting proposals, and archived history. Vertical plans here
are the source tree for the plan-vertical review class on
situationshipin.space; the portal holds the reviewed copies.

## Current entry points

Use task guides for reproduction and dated records for decisions and evidence.
Historical milestones stay in place; a later status summary supersedes an older
in-progress sentence without rewriting the original receipts.

| Area | Current state | Guide and records |
| --- | --- | --- |
| Polyhedral geometry | All seven stages are complete. The catalog and star prisms now have companion examples for opaque crossing faces, edge visibility and caller-supplied nets. | [C++ guide and plan](20261129.non_platonic_geometry.md), [November 29 session](sessions/20261129.non_platonic_geometry.md), [41-page print atlas](../../outputs/polyhedral-atlas/polyhedral-atlas.pdf) |
| Shadow type experiment | Outside, Incised and Incised-CCW90 each ship five OpenType faces. The recess and orientation change which parts of the stroke print in one ink. | [Fonts and specimens](../visual_workflow/tool_shadow_type.md), [upright recess](sessions/20261128.type_experiments_shadow_v2.md), [quarter-turned mounting](sessions/20261128.type_experiments_shadow_v3.md) |
| Print books and EPUB | Landscape facing legends and full-bleed portrait spreads implemented; 16 tests pass; v4 real books have 162/38 pages | [Publication workflow](../visual_workflow/tool_publication.md), [layout reference](../publication.md), [production session](sessions/20261114.publication_production.md), [mobile PDF record](sessions/20261114_pdf_optimization_mobile.md), [landscape/portrait plan](sessions/20261114_pod_expanded_v2.md), [v4 spreads](sessions/20261114_pod_expanded_v4.md) |
| Portrait API and banknote controls | Implemented; JSON C++ adapter and solid shadow masses remain proposed | [API entry](../portrait.md), [banknote exploration](20261114_banknote_portrait_api.md) |
| Anniversary currency | Stage 7 pairs the v7.0 normal-blend front with the v7.1 wild guilloche sheet. Both 22 × 17 inch masters are retained on rizal and regenerate at 600 dpi. The current pair still needs a proof on identified paper stock. | [From form studies to the finished sheets](../composition.md#anniversary-24), [current proof set](sessions/20261122.guilloche_anniversary_24_stage_7.md#current-proof-set), [print workflow](../visual_workflow/tool_portrait_print.md), [stage 3](sessions/20261114.guilloche_anniversary_24_stage_3.md), [stage 4](sessions/20261114.guilloche_anniversary_24_stage_4.md) |
| Expanded guilloche field | A 35-entry French, Dutch, Italian and American survey led to four native geometries and two plate paint operations. Eight editable scenes accompany the print comparison. | [Survey and implementation record](sessions/20261122.guilloche_expanded_field.md), [authoring guide](../generative_patterns/guilloche-expanded-field.md), [sheet preview](../generative_patterns/images/guilloche-expanded-field.png) |
| Holiday cards | V1 complete; v2 trials superseded; v3 and v4 each complete with 50 designs | [V1](sessions/20261114.dk_2026_holiday_v1.md), [v2](sessions/20261114.dk_2026_holiday_v2.md), [v3](sessions/20261114.dk_2026_holiday_v3.md), [v4 / fall-crazy-pants](sessions/20261114.dk_2026_holiday_v4.md) |
| MOSS and Here Lies Trouble | Full local episode delivered; H3 speech-reference input and local mouth adapter prepared; no H3 inference or new mouth performance accepted | [MOSS/local workflow](../visual_workflow/tool_moss_local.md), [durable production record](sessions/20261030.local_rendering_exploration_stage_5_durable_workflow.md), [H3 local/fal analysis](sessions/20261118_model_minimax_h3_explore.md), [fal Stage 4](sessions/20261117.fal.ai_stage_4.md) |
| Duotone 111 | The fourth Stage 4 review verified all 75,258 pictures of the 52:15.750 museum edit. The Stage 3 soundtrack, captions and chapter clock carry through. | [Fourth review and decoded-picture checks](sessions/20261125.moebius_style_transfer_stage_4.md#november-26-fourth-review), [Rizal file paths](sessions/20261125.moebius_style_transfer_stage_4.md#console-paths), [Qwen and Higgs trials](sessions/20261125.moebius_style_transfer_stage_4.md#local-image-and-voice-trials), [eight perspective cues](duotone-111-01-m337-cu73/plan-draft-v1.md#star-girls-three-perspectives-in-the-vertical-edition) |
| Native examples and Organica | Separate form/composition books; botanical revision and group selectors implemented | [Examples commands](examples-workflows.md), [Organica](../generative_patterns/organica.md), [botanical record](sessions/20261107.botanical_papyrus_cannabis_v2.md) |
| MSP projection and print setup | Metric grids accepted; printer and installation checks remain physical work | [Grid record](sessions/20261108.projection_grid_msp_3x3_metric.md), [P9000 notes](20261108_epson_9000_low_ink_gamut.md) |
| Documentation and reproduction | Published December 12, 2026. The manual covers eight generative families and a shared theory of composition. All five release tests passed. The live check verified 303 destinations across 14 pages. | [Combinatorics & Composition](../composition.md), [runnable studies](../composition-studies.md), [Proof review and documentation gaps](sessions/20261130.documentation_review_2.md#december-1-proof-review-and-documentation-gaps), [December 1 implementation](sessions/20261130.documentation_review_2.md#december-1-implementation), [November 30 survey](sessions/20261130.documentation_review_2.md), [November 14 review](sessions/20261114.documentation_review.md) |

## Verticals

| Vertical | Directory | Key artifacts |
|---|---|---|
| ai-time-to-die | [`time-to-die-ai/`](time-to-die-ai/) | [plan draft v1](time-to-die-ai/proposal_vertical_v1.md), [formal plan v2](time-to-die-ai/proposed_vertical_v2.md) (+ [special-topics](time-to-die-ai/proposed_vertical_v2.special-topics.md) and [PDF](time-to-die-ai/proposed_vertical_v2.pdf)), [draft 2](time-to-die-ai/draft-2.md), [draft 8](time-to-die-ai/draft-8.md), [session log](time-to-die-ai/explore_futures.20260813.md) |
| Here Lies Trouble | [`here-lies-trouble/`](here-lies-trouble/) | [Current local Stage 5 and full episode](sessions/20261030.local_rendering_exploration_stage_5_durable_workflow.md), [MOSS/local guide](../visual_workflow/tool_moss_local.md); earlier [provider Stage 5](sessions/20261027.here_lies_trouble_stage_5.md), [Stage 4 baseline](sessions/20261026.here_lies_trouble_stage_4_production_details.md), [budget](sessions/20261026.here_lies_trouble_stage_4_production_breakdown.md), [format fit](sessions/20261026.here_lies_trouble_format_fit.md), [cut v1](here-lies-trouble/cut-v1.md) |
| Seedance | [`seedance/`](seedance/) | [audio-first workflow](seedance/audio.md), [Higgs](seedance/audio-higgs.md), [test plan](seedance/test-plan.md), [visual method](seedance/visual-method.md), [plan](seedance/plan.md) |
| Blade Runner motion seeds | [`blade-runner/`](blade-runner/) | [motion seeds](blade-runner/motion-seeds.md) |

## Session logs

Dated exploration logs live in [`sessions/`](sessions/):

- [2026-11-30 Documentation review 2](sessions/20261130.documentation_review_2.md) — November changes, current guides and enrichment priorities.
- [2026-11-29 Polyhedral geometry](sessions/20261129.non_platonic_geometry.md) — geometry headers, the 123-solid convex catalog, the print atlas, and the December 11 completion of stages 6–7.
- [2026-10-30 Local Stage 5 durable workflow](sessions/20261030.local_rendering_exploration_stage_5_durable_workflow.md) —
  Opening-v7 approved November 1; the complete 52:35.375 episode is delivered for review.
  The accepted treatment uses complete walking surfaces,
  a full unicorn cycle, preserved cat/dog cadence, and conversation restricted
  to actual side-by-side neighbors. Records exact inputs, software, replay,
  verification, resource admission, full-episode continuation and review decisions.
- [2026-10-30 Local rendering exploration Stage 5](sessions/20261030.local_rendering_exploration_stage_5.md) —
  ten-minute opening-v6 delivered for human review using saved Seedance walking
  poses and real head views, registered mouths, revised bird contact, and
  preserved OSM scenery/incidental animals. Includes the complete published
  audio review and the November source-library prompt/budget plan. See the
  execution record for current production status and open human review items.
- [2026-10-29 Local rendering exploration Stage 4](sessions/20261029.local_rendering_exploration_stage_4.md) —
  approved Plan B motion-data workflow; five-minute opening-v5 delivered
  with connected skin, distinct cadences, partner attention, revised landing
  and continuous OSM-based scenery. Exact media, captions and restart checks
  passed. October 30 human review accepts scenery/location tracking and
  incidental animals, and requests further gait, gaze and bird-contact work
  in local Stage 5. Appendix C records the earlier fixes and production details.
  The [standalone opening-v5 workflow](sessions/20261029.local_rendering_exploration_stage_4_durable_workflow.md)
  adds exact replay/restore instructions, architecture diagrams and open
  human-review decisions.
  Earlier candidates, Plan A labeling instructions and animal-motion source
  research remain preserved.
- [2026-10-28 Local rendering Stage 3](sessions/20261028.local_rendering_exploration_stage_3.md) —
  technically delivered 512-step canary and 30-second opening with exact
  dialogue and verified restart. Human review requires mouth, gait, gaze and
  scenery revisions; verbatim feedback is retained in Appendix A.
- [2026-10-28 Local rendering Stage 2](sessions/20261028.local_rendering_exploration_stage_2.md) —
  Stage 4 frame curation and appearance LoRA pilot; MOSS-Image-Base on
  rizal's Quadro RTX 4000, measured CUDA/full-backbone backward feasibility,
  whole-clip holdouts, pinned runtime and matched image comparison;
  user accepts the improvement and selects MOSS/LoRA as the primary appearance path.
- [2026-10-27 Local rendering Stage 1](sessions/20261027.local_rendering_exploration_stage_1.md) —
  completed six-second controlled proof, five Qwen/FLUX image attempts,
  measured Wan runtime limit and guided VACE result; rig selected for
  performance control; version 2 gaze accepted, version 3 animal artwork
  still needing improvement; appearance learning continues in Stage 2;
  verified evidence and restart details;
  [parent exploration](sessions/20261027.local_rendering_exploration.md).
- [2026-10-27 Here Lies Trouble Stage 5](sessions/20261027.here_lies_trouble_stage_5.md) —
  speaking mouths, noticeable reciprocal gaze, prepared canary audio,
  acceptance gate, November 1 credit forecast, restart steps and checked
  local dyad status. Stage 4 source and completed-render history remain
  in the October 26 production documents.
- [2026-10-26 Here Lies Trouble production](sessions/20261026.here_lies_trouble_stage_4_production_details.md) —
  canonical draft 4, four fixed voices and complete 52:35.375 speech;
  103 seconds of Stage 4 picture rendered, terrain accepted and reciprocal
  gaze unfinished. Stage 5 adds speaking mouths and readable gaze, with
  a six-second audio reference prepared. November 1 is the target retry
  date; the last verified balance is 40 credits and no refill is confirmed.
  Saved state.
- [2026-09-30 Examples review 2](sessions/20260930.make_examples_review_2.md) —
  current meta-form discovery repair, approved repeat consolidation and dated
  logo cover; proposed shared legends, reading order, parameter-space coverage
  for every older/newer form, and wild/two-/three-family crossover coverage
  grounded in the praised original examples.
- [2026-09-30 Unified screen media glitch API plan](sessions/20260930.meta_screen_media_glitch_api.md) —
  film, VCR, TV-broadcast and satellite catalog; primary-source proposals;
  facade design and alternatives, the standard page-748 plate format, and
  horizontal/vertical review delivery.
- [2026-09-30 Decasia 2 delivery](sessions/20260930.decasia-2.md) —
  unified film glitch across six Decasia cuts and Forbidden Quest as pattern 7,
  sub-source analysis, shared implementation and documentation, controlled
  and temporal examples grids; 66-page review PDF and complete horizontal /
  vertical reels, technically verified; the complete horizontal reel received
  a human high pass.
- [2026-09-29 Decasia film decay](sessions/20260929.decasia-nitrate-silent-decay.md) —
  six reference-informed film patterns, installed `/2` API, native parameter atlas,
  source sampling and movie integration; [usage](../generative_movement/film-decay.md).

- [2026-09-29 Meta guilloche 2](sessions/20260929.meta_guilloche_2.md) —
  completed Review 4 stills/PDF and four compact MKVs, human revision
  history and complete-background exit verification;
  [rendering workflow](../visual_workflow/tool_guilloche.md).
- [2026-09-29 moiré motion/glitch pass](sessions/20260929.moire_glitch_motion.md)
  — seven glitch families applied to the completed 23-plate companion,
  with compact vertical and horizontal versions.
- [2026-09-28 enrichment survey](sessions/20260928.meta_guilloche_survey.md)
  and [native implementation](sessions/20260928.meta_guilloche_implementation.md)
  — the API/gallery foundation for the later film studies.
- [2026-08-08](sessions/20260808.md) ·
  [2026-08-09](sessions/20260809.md) ·
  [2026-08-10](sessions/20260810.md) ·
  [2026-08-11](sessions/20260811.md) ·
  [2026-08-12](sessions/20260812.md) ·
  [restart here](sessions/20260812.restart_here.md) ·
  [2026-08-14](sessions/20260814.planning_review_class.md) ·
  [2026-08-15 restart](sessions/20260815.restart_here.md) ·
  [2026-08-16 guilloche](sessions/20260816.dutch_guilloche.md)

## Cross-cutting

- [Geometry headers, polyhedral catalog, and print atlas](20261129.non_platonic_geometry.md)
- [Epson P9000 Commercial Edition low-ink colors and gamut notes](20261108_epson_9000_low_ink_gamut.md)
  — Metallic Photo Paper Glossy, confirmed ink inventory, reconstructed PDF
  swatches, MSP palette context, and Fedora/CUPS profile and status retrieval.
- [Milestone 0 baseline](sessions/20260808.milestone_0_baseline.md)
- [Vertical-series visual form](sessions/20260809.vertical-form.md)
- [Vector text overlay proposal](sessions/20260814.vector-text-overlay-proposal.md)
- [Transcription enrichment workflow](../transcription-enrichment_workflow.md)

## Archive

Historical or superseded material lives alongside the current notes:
[seedance proposal](seedance/seedance.md) ·
[seedance auth guide](seedance/seedance-auth.md).
