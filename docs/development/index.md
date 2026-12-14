# Development notes

[Manual](../../index.md)

Find a [project plan](#projects) or [browse the session logs by date](sessions/index.md).
The table below pairs current results with the guides and evidence behind them.

## Current entry points

| Area | Current state | Guide and records |
| --- | --- | --- |
| C++ namespace | The move from `svg::` to `izzi::` landed on `main` in `9ba4da07`. All 273 tests passed with GCC and Clang after reruns. Downstream migrations and the Izzi 5 release are pending. | [Migration guide](../installing.md#migrating-from-izzi-4), [Review 6 status](sessions/20261213.documentation_review_6_namespaces.md#completion-status) |
| Annual line graphs | Kusama v2 is live on all ten Alpha60 results pages for 2017–2026. Mouse, touch, and keyboard selection passed at phone and desktop widths. | [Picker guide](../generative/visualization/kusama-and-chord.md#interactive-title-picker), [Stage 2 releases and verification](sessions/20261211.line_graph_hover_ux_kusama_v2.md#stage-2-rollout-20172026) |
| Polyhedral geometry | All seven stages are complete. The catalog and star prisms now have companion examples for opaque crossing faces, edge visibility and caller-supplied nets. | [C++ guide and plan](../generative/geometry.md), [November 29 session](sessions/20261129.non_platonic_geometry.md), [41-page print atlas](../../outputs/polyhedral-atlas/polyhedral-atlas.pdf) |
| Shadow type experiment | Outside, Incised and Incised-CCW90 each ship five OpenType faces. The recess and orientation change which parts of the stroke print in one ink. | [Fonts and specimens](../workflow/visual/tool_shadow_type.md), [upright recess](sessions/20261128.type_experiments_shadow_v2.md), [quarter-turned mounting](sessions/20261128.type_experiments_shadow_v3.md) |
| Print books and EPUB | Landscape facing legends and full-bleed portrait spreads implemented; 16 tests pass; v4 real books have 162/38 pages | [Publication workflow](../workflow/visual/tool_publication.md), [layout reference](../publication.md), [production session](sessions/20261114.publication_production.md), [mobile PDF record](sessions/20261114.pdf_optimization_mobile.md), [landscape/portrait plan](sessions/20261114.pod_expanded_v2.md), [v4 spreads](sessions/20261114.pod_expanded_v4.md) |
| Portrait API and tapered cut controls | Implemented; JSON C++ adapter and solid shadow masses remain proposed | [API entry](../generative/raster_transformations.md#portrait-engraving), [stipple and hatch study](../generative/raster_transformations.md#exploration-design) |
| Anniversary currency | Stage 7 pairs the v7.0 normal-blend front with the v7.1 wild guilloche sheet. Both 22 × 17 inch masters are retained on rizal and regenerate at 600 dpi. The current pair still needs a proof on identified paper stock. | [From form studies to the finished sheets](../composition/index.md#anniversary-24), [current proof set](sessions/20261122.guilloche_anniversary_24_stage_7.md#current-proof-set), [print workflow](../workflow/visual/tool_portrait_print.md), [stage 3](sessions/20261114.guilloche_anniversary_24_stage_3.md), [stage 4](sessions/20261114.guilloche_anniversary_24_stage_4.md) |
| Expanded guilloche field | A 35-entry French, Dutch, Italian and American survey led to four native geometries and two plate paint operations. Eight editable scenes accompany the print comparison. | [Survey and implementation record](sessions/20261122.guilloche_expanded_field.md), [authoring guide](../generative/patterns/guilloche-expanded-field.md), [sheet preview](../generative/patterns/images/guilloche-expanded-field.png) |
| Holiday cards | V1 complete; v2 trials superseded; v3 and v4 each complete with 50 designs | [V1](sessions/20261114.dk_2026_holiday_v1.md), [v2](sessions/20261114.dk_2026_holiday_v2.md), [v3](sessions/20261114.dk_2026_holiday_v3.md), [v4 / fall-crazy-pants](sessions/20261114.dk_2026_holiday_v4.md) |
| Here Lies Trouble | The first ten minutes passed review. The full Stage 5 episode awaits review with the original four voices and optional English captions. | [Watch the film (52:35)](https://situationshipin.space/review/here-lies-trouble-local-full-20261117/) · [Review notes](#here-lies-trouble) · [MOSS workflow](../workflow/visual/tool_moss_local.md#current-state) |
| Duotone 111 | On December 13 the director chose Take 1 of Star Girl waiting in the café. The Workprint 3 master still shows the earlier performance. | [Next edit](#duotone-111) · [Workprint 3 master and screening files](sessions/20261207.video_project_duotone_workprint_3.md#workprint-3-files-on-rizal) |
| Native examples and Organica | The December 13 form book passed with 397 forms and 1,263 plates after the color-dyad inventory fix. The v4 botanical audit covers the remaining forms and their use as ornament. | [Study results](sessions/20261213.documentation_review_6_namespaces.md#form-study-export), [Examples commands](../examples/workflows.md), [Organica](../generative/patterns/organica.md), [v2 papyrus and cannabis](sessions/20261107.botanical_v2_papyrus_cannabis.md), [v3 Saguaro](sessions/20261210.botanical_v3_saguaro_revisited.md), [v4 audit and plan](sessions/20261210.botanical_revisited_v4.md) |
| MSP projection and print setup | Metric grids accepted; printer and installation checks remain physical work | [Grid record](sessions/20261108.projection_grid_msp_3x3_metric.md), [P9000 notes](../workflow/visual/epson-p9000.md) |
| Documentation and reproduction | The December 13 Review 5 deployment passed all 316 live URL checks. The Izzi 5 manual passed its local preview and awaits publication. | [Review 5 deployment](sessions/20261213.documentation_review_5_restructure.md#public-release), [Review 6 verification](sessions/20261213.documentation_review_6_namespaces.md#verification), [API generation](../building.md#documentation-checks-and-api-generation) |

<a id="verticals"></a>
<a id="archive"></a>

## Projects

Each project keeps its plans under `docs/development/projects/`. The
plan generator creates the first
draft. See [Building and testing](../building.md#additional-make-targets)
for the commands.

| Project | Plans and working material |
| --- | --- |
| Time to Die | [First proposal](projects/time-to-die-ai/proposal_vertical_v1.md) · [Draft 2](projects/time-to-die-ai/draft-2.md) · [Draft 8](projects/time-to-die-ai/draft-8.md) · [Session notes](projects/time-to-die-ai/explore_futures.20260813.md) |
| Time to Die assessments | [Plan v2](projects/time-to-die-ai/proposed_vertical_v2.md) · [v2 PDF](projects/time-to-die-ai/proposed_vertical_v2.pdf) · [v2 synthesis](projects/time-to-die-ai/proposed_vertical_v2.special-topics.md) · [Proposal v3](projects/time-to-die-ai/proposal_vertical_v3.md) · [Plan v3](projects/time-to-die-ai/proposed_vertical_v3.md) · [v3 PDF](projects/time-to-die-ai/proposed_vertical_v3.pdf) · [v3 synthesis](projects/time-to-die-ai/proposed_vertical_v3.special-topics.md) · [Outcomes v4](projects/time-to-die-ai/proposed_vertical_v4.assess-outcomes.md) · [v4 PDF](projects/time-to-die-ai/proposed_vertical_v4.pdf) |
| Audit Usage Blackout | [First draft](projects/audit-usage-blackout/plan-draft-v1.md) · [Second draft and render notes](projects/audit-usage-blackout/plan-draft-v2.md) |
| Blade Runner | [Motion seeds](projects/blade-runner/motion-seeds.md) |
| Cartofreako | [First plan](projects/cartofreako-v1/plan-draft-v1.md) |
| Duotone 111 | [Workprint 3 and the December 13 edit decision](#duotone-111) · [Director’s screening notes](sessions/20261207.video_project_duotone_workprint_3.md#december-8-screening-and-directors-notes) · [Workprint 2](sessions/20261206.video_project_duotone_workprint_2.md#december-7-ltx-review) · [Screenplay revisions](https://situationshipin.space/review/duotone-111-script-revisions/) · [Plan and source material](projects/duotone-111-01-m337-cu73/plan-draft-v1.md) |
| Here Lies Trouble | [Watch the full episode](https://situationshipin.space/review/here-lies-trouble-local-full-20261117/) · [Stage 5 and the next review](#here-lies-trouble) · [Production record](sessions/20261030.local_rendering_exploration_stage_5.md#current-production--november-1-2026) · [Local replay](sessions/20261030.local_rendering_exploration_stage_5_durable_workflow.md) |
| Here Lies Trouble early work | [First cut](projects/here-lies-trouble/cut-v1.md) · [Vendor log](projects/here-lies-trouble/cut-v1.seedance-log.md) · [Visual test](projects/here-lies-trouble/visual-test.md) · [Episode 1 revision](projects/here-lies-trouble/episode-01-v2.md) · [Vertical episode](projects/here-lies-trouble/full-vertical.md) · [Motion approval](projects/here-lies-trouble/provider-auth-motion.md) · [Scene approval](projects/here-lies-trouble/provider-auth-full-length-scene.md) |
| Seedance | [Proposal](projects/seedance/seedance.md) · [Authorization](projects/seedance/seedance-auth.md) · [Plan](projects/seedance/plan.md) · [Audio](projects/seedance/audio.md) · [Higgs](projects/seedance/audio-higgs.md) · [Visual method](projects/seedance/visual-method.md) · [Tests](projects/seedance/test-plan.md) |
| Transcription enrichment | [Pipeline and FDX contract](projects/transcription-enrichment/workflow.md) · [Screenplay guide](../workflow/audio/transcription-enrichment.md) |

### Duotone 111

**December 13, 2026 · Star Girl’s waiting scene.** The director chose
[Take 1 for the ordering break](sessions/20261208.video_project_duotone_workprint_3_conversational_motion.md#star-girl-waiting-during-the-ordering-break).
The preview places the six-second take at **02:42.500–02:48.500**. Star Girl
rests her chin on her clasped hands as the cat crosses the café. She looks
up just before Bon Bon enters from the left. The master still has the
earlier performance. The next edit will check her glance against his entrance.

**Workprint 3** runs **48:37.583** across 12 chapters. Bon Bon now walks
through the rotunda, the poodle collects the table card, and the actors’
[gestures follow individual lines](sessions/20261208.video_project_duotone_workprint_3_conversational_motion.md#directing-the-conversation).
The December 8 revision brings the cat, collared dog, unicorn and albatross
from *Here Lies Trouble* into the museum. The [revised master and screening copy](sessions/20261207.video_project_duotone_workprint_3.md#workprint-3-files-on-rizal)
are on Rizal. For new performances, the director approved
[local LTX-2.5 animation on Ord](sessions/20261205.model_ltx-2.5_explore.md#seedance-references-for-the-full-feature)
using Seedance references at portrait 1080p.

[Star Girl’s eight perspective cues](projects/duotone-111-01-m337-cu73/plan-draft-v1.md#star-girls-three-perspectives-in-the-vertical-edition) ·
[Stage 4 review](sessions/20261125.moebius_style_transfer_stage_4.md#november-26-fourth-review) ·
[Earlier files on Rizal](sessions/20261125.moebius_style_transfer_stage_4.md#console-paths) ·
[Qwen and Higgs trials](sessions/20261125.moebius_style_transfer_stage_4.md#local-image-and-voice-trials) ·
[MiniMax comparison](sessions/20261204.model_minimax_h3_v2.md#getting-1080p-output-for-duotone-111)

### Here Lies Trouble

**[Watch the complete Stage 5 episode](https://situationshipin.space/review/here-lies-trouble-local-full-20261117/).**
The November 17 screening copy runs **52:35.375** in 720p with the original
dialogue and selectable English captions. The [November 1 delivery](sessions/20261030.local_rendering_exploration_stage_5_durable_workflow.md#complete-episode-delivered--november-1-production)
passed picture and sound checks across 75,729 frames at 1080 × 1920 and
24 fps. The v7 opening is approved. The [full-film review](sessions/20261117.workflow_diagrams_and_hlt_review.md#remaining-work)
remains open. Watch how the walkers exchange glances, how their feet meet the ground and
whether mouths and captions stay in time with the dialogue.

**November 18 · Cat dialogue.** A 6.375-second voice sample and a
reference image are ready for the [H3 lip-sync test](sessions/20261118.model_minimax_h3_explore.md#decision-and-work-completed).
The [local renderer test](sessions/20261118.model_minimax_h3_explore.md#implemented-local-interface-and-reproducibility)
confirmed that the cat’s jaw can move without changing the surrounding
drawing. The H3 run and review of a replacement performance are still pending.

[Cat speech experiment](sessions/20261118.model_minimax_h3_explore.md#cat-speech-experiment-and-integration-with-the-current-renderer) ·
[Stage 4 voice comparisons](sessions/20261117.fal.ai_stage_4.md#audio-and-voices-local-baselines-fal-options-and-dialects)

<a id="cross-cutting"></a>

## Session logs

The [session archive](sessions/index.md) lists briefs, experiments, decisions
and verification results by month. For the changes to this manual, see
[Review 5](sessions/20261213.documentation_review_5_restructure.md#completion-status).
