# Visual workflow — tool: Seedance image-to-video

[Manual](../../../index.md) › [Workflows](../index.md) › [Visual](index.md)

First-pass sort for the configured provider video path.

- Adapter scripts (private): `build/private/seedance2-submit-one.sh`,
  `build/private/seedance2-poll-one.sh`, `build/private/seedance2-download-one.sh`.
- Canary specs: `examples/seedance2/here-lies-trouble-episode-01-frogtown.v2.motion-canary-0{1,2,3}.json`.
- Delivery contract: image-to-video, 5 s (canaries) or segments (scenes),
  720p expected (delivered 496x864 in practice — recorded in failure loops
  `TC-LOOP-SEEDANCE-PRO-720P-RETURNED-496X864-001.json`), `generate_audio: false`.
- Cost gate: prior 5 s pro 1080p job 120 credits; 720p estimate 60 credits;
  hard-stop and quote verification before any submission; see
  `docs/development/projects/here-lies-trouble/provider-auth-motion.md`.

Status: `FIRST-PASS-SORT; NO-REMOVAL`

## Duotone 111 private reference

For the December 6 workprint, Seedance fetched the approved MOSS poodle drawing from a temporary GitHub link scoped to one PNG. The staging script appended the filename so the URL ended in `.png`, confirmed that GitHub denied the same token access to the repository README, and matched the downloaded bytes to the local drawing. The capture ledger records the drawing’s SHA-256 and the charge. Rizal saved the capture. Ord used two of its frames to animate the poodle’s entrance and tea service for the December 7 cut. Reference staging script · Capture ledger · [Published LTX review and screening paths](../../development/sessions/20261206.video_project_duotone_workprint_2.md#december-7-ltx-review)
