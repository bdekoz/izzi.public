# Development notes

[Manual](../../index.md)

Find a [project plan](#projects) or [browse the session logs by date](sessions/index.md).
The table below pairs current results with the guides and evidence behind them.

## Current entry points

| Area | Current state | Guide and records |
| --- | --- | --- |
| Annual line graphs | Kusama v2 is live on all ten Alpha60 results pages for 2017–2026. Mouse, touch, and keyboard selection passed at phone and desktop widths. | [Picker guide](../generative/visualization/kusama-and-chord.md#interactive-title-picker), [Stage 2 releases and verification](sessions/20261211.line_graph_hover_ux_kusama_v2.md#stage-2-rollout-20172026) |
| Polyhedral geometry | All seven stages are complete. The catalog and star prisms now have companion examples for opaque crossing faces, edge visibility and caller-supplied nets. | [C++ guide and plan](../generative/geometry.md), [November 29 session](sessions/20261129.non_platonic_geometry.md), [41-page print atlas](../../outputs/polyhedral-atlas/polyhedral-atlas.pdf) |
| Shadow type experiment | Outside, Incised and Incised-CCW90 each ship five OpenType faces. The recess and orientation change which parts of the stroke print in one ink. | [Fonts and specimens](../workflow/visual/tool_shadow_type.md), [upright recess](sessions/20261128.type_experiments_shadow_v2.md), [quarter-turned mounting](sessions/20261128.type_experiments_shadow_v3.md) |
| Print books and EPUB | Landscape facing legends and full-bleed portrait spreads implemented; 16 tests pass; v4 real books have 162/38 pages | [Publication workflow](../workflow/visual/tool_publication.md), [layout reference](../publication.md), [production session](sessions/20261114.publication_production.md), [mobile PDF record](sessions/20261114.pdf_optimization_mobile.md), [landscape/portrait plan](sessions/20261114.pod_expanded_v2.md), [v4 spreads](sessions/20261114.pod_expanded_v4.md) |
| Portrait API and tapered cut controls | Implemented; JSON C++ adapter and solid shadow masses remain proposed | [API entry](../generative/raster_transformations.md#portrait-engraving), [stipple and hatch study](../generative/raster_transformations.md#exploration-design) |
| Anniversary currency | Stage 7 pairs the v7.0 normal-blend front with the v7.1 wild guilloche sheet. Both 22 × 17 inch masters are retained on rizal and regenerate at 600 dpi. The current pair still needs a proof on identified paper stock. | [From form studies to the finished sheets](../composition/index.md#anniversary-24), [current proof set](sessions/20261122.guilloche_anniversary_24_stage_7.md#current-proof-set), [print workflow](../workflow/visual/tool_portrait_print.md), [stage 3](sessions/20261114.guilloche_anniversary_24_stage_3.md), [stage 4](sessions/20261114.guilloche_anniversary_24_stage_4.md) |
| Expanded guilloche field | A 35-entry French, Dutch, Italian and American survey led to four native geometries and two plate paint operations. Eight editable scenes accompany the print comparison. | [Survey and implementation record](sessions/20261122.guilloche_expanded_field.md), [authoring guide](../generative/patterns/guilloche-expanded-field.md), [sheet preview](../generative/patterns/images/guilloche-expanded-field.png) |
| Holiday cards | V1 complete; v2 trials superseded; v3 and v4 each complete with 50 designs | [V1](sessions/20261114.dk_2026_holiday_v1.md), [v2](sessions/20261114.dk_2026_holiday_v2.md), [v3](sessions/20261114.dk_2026_holiday_v3.md), [v4 / fall-crazy-pants](sessions/20261114.dk_2026_holiday_v4.md) |
| MOSS and Here Lies Trouble | Full local episode delivered; H3 speech-reference input and local mouth adapter prepared; no H3 inference or new mouth performance accepted | [MOSS/local workflow](../workflow/visual/tool_moss_local.md), [durable production record](sessions/20261030.local_rendering_exploration_stage_5_durable_workflow.md), [H3 local/fal analysis](sessions/20261118.model_minimax_h3_explore.md), [fal Stage 4](sessions/20261117.fal.ai_stage_4.md) |
| Duotone 111 | The director selected Star Girl waiting, Take 1, for the ordering break at 02:42.500. The Workprint 3 master still has the earlier performance. Local LTX-2.5 on ord is approved for animating new actions from Seedance references at portrait 1080p. | [Take 1 and café preview](sessions/20261208.video_project_duotone_workprint_3_conversational_motion.md#star-girl-waiting-during-the-ordering-break), [Workprint 3 master and review files](sessions/20261207.video_project_duotone_workprint_3.md#workprint-3-files-on-rizal), [Fourth review and decoded-picture checks](sessions/20261125.moebius_style_transfer_stage_4.md#november-26-fourth-review), [Rizal file paths](sessions/20261125.moebius_style_transfer_stage_4.md#console-paths), [Qwen and Higgs trials](sessions/20261125.moebius_style_transfer_stage_4.md#local-image-and-voice-trials), [eight perspective cues](projects/duotone-111-01-m337-cu73/plan-draft-v1.md#star-girls-three-perspectives-in-the-vertical-edition), [LTX-2.5 opening and feature reference plan](sessions/20261205.model_ltx-2.5_explore.md#seedance-references-for-the-full-feature), [MiniMax and other 1080p options](sessions/20261204.model_minimax_h3_v2.md#getting-1080p-output-for-duotone-111) |
| Native examples and Organica | Separate form/composition books and botanical group selectors. The v4 audit covers the remaining forms and their use as ornament. | [Examples commands](../examples/workflows.md), [Organica](../generative/patterns/organica.md), [v2 papyrus and cannabis](sessions/20261107.botanical_v2_papyrus_cannabis.md), [v3 Saguaro](sessions/20261210.botanical_v3_saguaro_revisited.md), [v4 audit and plan](sessions/20261210.botanical_revisited_v4.md) |
| MSP projection and print setup | Metric grids accepted; printer and installation checks remain physical work | [Grid record](sessions/20261108.projection_grid_msp_3x3_metric.md), [P9000 notes](../workflow/visual/epson-p9000.md) |
| Documentation and reproduction | The source manual now groups guides by subject and builds one API reference. The navigation audit covers the manual, galleries, projects, session archive and API. | [December 13 status and checks](sessions/20261213.documentation_review_5_restructure.md#completion-status), [Composition](../composition/index.md), [studies](../composition/studies.md), [Examples](../examples/index.md), [Generative families](sessions/20261213.documentation_review_5_restructure.md#generative-families), [Workflows](../workflow/index.md), [API generation](../building.md#documentation-checks-and-api-generation) |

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
| Duotone 111 | [Plan and source material](projects/duotone-111-01-m337-cu73/plan-draft-v1.md) · [Workprint 3](sessions/20261208.video_project_duotone_workprint_3_conversational_motion.md) |
| Here Lies Trouble | [First cut](projects/here-lies-trouble/cut-v1.md) · [Vendor log](projects/here-lies-trouble/cut-v1.seedance-log.md) · [Visual test](projects/here-lies-trouble/visual-test.md) · [Episode 1 revision](projects/here-lies-trouble/episode-01-v2.md) · [Vertical episode](projects/here-lies-trouble/full-vertical.md) |
| Here Lies Trouble production | [Motion approval](projects/here-lies-trouble/provider-auth-motion.md) · [Scene approval](projects/here-lies-trouble/provider-auth-full-length-scene.md) · [Local replay](sessions/20261030.local_rendering_exploration_stage_5_durable_workflow.md) |
| Seedance | [Proposal](projects/seedance/seedance.md) · [Authorization](projects/seedance/seedance-auth.md) · [Plan](projects/seedance/plan.md) · [Audio](projects/seedance/audio.md) · [Higgs](projects/seedance/audio-higgs.md) · [Visual method](projects/seedance/visual-method.md) · [Tests](projects/seedance/test-plan.md) |
| Transcription enrichment | [Pipeline and FDX contract](projects/transcription-enrichment/workflow.md) · [Screenplay guide](../workflow/audio/transcription-enrichment.md) |

<a id="cross-cutting"></a>

## Session logs

The [session archive](sessions/index.md) lists briefs, experiments, decisions
and verification results by month. For the changes to this manual, see
[Review 5](sessions/20261213.documentation_review_5_restructure.md#completion-status).
