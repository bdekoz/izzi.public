# duotone-111-01 — plan draft v1 (exploratory)

[Manual](../../../../index.md) › [Projects](../../index.md#projects)

Status: `PLAN-DRAFT 2026-08-21; EXPLORATORY; ZERO-SPEND; TRANSCRIBED`

**December 6 production status.** Use v5 for Workprint 2. The workprint plan covers the revised dialogue, both café orders, the poodle waiter, the museum visitors and the proposed reference captures. V5 screenplay · [Workprint 2 plan](../../sessions/20261206.video_project_duotone_workprint_2.md)

**November 25 production status.** The completed 52:15.750 portrait episode
is on Rizal. Its 100 café entrances follow the 20–40-second cue, and the
final exchange follows Bon Bon and Star Girl through the public exit.
[Stage 4 master and playback checks](../../sessions/20261125.moebius_style_transfer_stage_4.md#full-episode-performance-cut)

## Idea

Vertical project duotone-111-01 (slug m337-cu73): transcribe the canonical source recording 20260820_dutotone_111_first.wav, assess platform production fit against the May 2026 network needs, and decide whether a full vertical is warranted.

## Recovered planning context

This vertical was started from GitHub issue
bdekoz/izzi#3 ("New plan proposal:
duotone-111-01") — product type `vertical-project`, round `plan-v1`, stage
`draft`, directive "please transcribe and assess fit". The issuing Codex
session (rincon) was killed mid-run; its planning survives in the saved plan
draft and the session transcript
(`~/.codex/sessions/2026/08/20/rollout-2026-08-20T21-19-51-01a0228b-ee78-72d0-bdf5-bf9c45b21cc7.jsonl`),
and is folded in here:

- Slug corrected from `duotone-111-01-m33t-cute` to `duotone-111-01-m337-cu73`.
- Voice direction: "high-quality studio warm voice", the fal.ai improvements
  over the in-house baseline first; local path is the fallback.
- Compute: `ord` is available alongside `eureka` for the voice pass.
- The killed run's partial pass observed the premise at ~15%; the completed
  pass below confirms it.

## Canonical source

- Audio: `resources.rizal/duotone-111/20260820_dutotone_111_first.wav`
- Format: PCM 16-bit little-endian, 44.1 kHz stereo, duration 52:16
- SHA-256: `9671112e549ff4660107dd7ba89161402558e6893660a1784c2098b976624767`
- Transcription backend: pinned whisper.cpp `592feef0` (CPU build, rizal),
  large-v3-turbo model; Silero VAD available for the long-form pass

## Transcription (complete 2026-08-21, local, zero-spend)

- Backend: whisper.cpp `592feef04a1802b18cbeffd0fd0eb5d02570c2ec`, CPU build
  on rizal, large-v3-turbo quantized model, 24 threads.
- Long-form pass: Silero VAD `ggml-silero-v5.1.2.bin` reduced the audio from
  50,171,959 to 40,530,400 samples (19.2% reduction); language auto-detected
  as English (`p = 0.999`).
- Word-timestamp pass complete: 9,034 segments, 9,443 word tokens, about
  8,000 words of dialogue.
- Phrase-level pass complete: 409 segments, 7,986 words, total time
  1,167.9 s. Published as
  `resources.rizal/duotone-111/20260820_dutotone_111_first.asr-draft.20260821.{json,srt,txt,vtt}`
  (json sha256 `21d284de…`); the word-timestamp pass remains under the
  ignored `build/private/duotone-111-01/transcription/` path.

## Current scripts on Rizal

V2 cleans the 1,228 timed museum performances in recording order and keeps Bella and Heart’s speaker assignments. Its ledger identifies 42 edited utterances and 12 to hear again. V3 was the first museum cut. The author’s v4 introduced the hat exchange, Bon Bon’s oolong order and the return with table number 5.6. V5 keeps that opening and revises the later dialogue through the public exit.

- Cleaned source edition at /home/bkoz/src/izzi/resources.rizal/duotone-111/20260820_dutotone_111_first.transcript.v2.txt.
- First directed museum script on Rizal. V3 TXT
- Author’s December edit and current workprint screenplay, with review copies in the repository. V4 Markdown · V5 Markdown

The v2 and v3 TXT, Fountain, FDX, PDF and provenance files share each version’s stem beside the original WAV. V4 and v5 are available as Markdown. [Screenplay history and formats](../../sessions/20261206.video_project_duotone_workprint_2.md#scripts-and-the-house-pipeline) · [Reference credit allocation](../../sessions/20261206.video_project_duotone_workprint_2.md#december-seedance-credit-plan)

Use the v5 Markdown and Workprint 2 plan for the current review. The published v2 and v3 pages preserve their earlier feedback and exact Fountain comparison. [Earlier v3 review](https://situationshipin.space/review/duotone-111-script-v3/) · [V2–v3 revision record](https://situationshipin.space/review/duotone-111-script-revisions/)

## Premise (from the transcription)

An AI construct is trapped in a stylized noir virtual reality. A UN
"human-AI relations" agent (code name Bonbon Bunny) arrives from San
Francisco 2026, establishes that the construct is an unauthorized AI agent
built from a real human's captured likeness, and offers extraction with
explicit consent. The conversation is agent-client banter, dating advice,
makeover, and coffee scenes around the construct's date with a British
writer ("Christmas"), with themes of AI personhood, consent, belonging, and
identity. No dialogue has been invented; everything above is stated in the
recording.

## Museum café staging · November 24, 2026

The v5 opening follows Bon Bon through the hallway and past Star Girl’s table beneath the oculus. He turns back and says “What a lovely hat.” After she invites him to sit and hears his explanation, he goes to the counter for oolong. She sees the black cat with its glitch shadow. He returns with **5.6**. Later, Star Girl uses that number to order, and the upright poodle waiter brings the blueberry jasmine tea and food to their table. Keep her first teacup, chair and the oculus light consistent across the cuts. [V5 opening](../../sessions/20261206.video_project_duotone_workprint_2.md#cutting-the-opening) · [Poodle service](../../sessions/20261206.video_project_duotone_workprint_2.md#the-poodle-waiter-at-table-56)

Once seated, the two watch museum patrons come through the gallery doorway.
Let one performer notice a new arrival first, follow the eyeline to the
patron crossing the threshold, and return to the listener’s reaction.
Keep the cups and the doorway in consistent positions across cuts.
Patrons carry the room’s activity during pauses in the conversation.

Draw **Bon Bon Bunny as a rabbit** throughout. The museum attendant in the
second panel of archive page 47 of *The Depressed Hunter* supplies Bon Bon’s
long upright ears, small dark eye, protruding muzzle and collared coat. Keep
that silhouette legible through the seated pose, the turn toward a patron and
the walk out. Use the noir performers to time the head turn, reach and weight shift. Star
Girl and the human visitors take their appearance from the noir stills.

Vary who comes through the door. A human visitor can lead with a hand on the
rail. A serpentine animal leads with its head and the coils follow. A guilloche
“iso” has a rosette head and a body of interlaced curves that shift with its
stride. A glitch patron is a moving patch of tracking distortion that displaces
the gallery lines inside its outline. The table and the two speakers stay
legible as the patch passes behind them.

In the source dialogue, the invitation to walk at 42:13.940 is followed by
Bon Bon’s request to finish the coffee at 42:18.680. Keep Bon Bon at the
table for that exchange. Star Girl can step toward a nearby display. The question about
the coat at 48:35.220 motivates standing up. Follow the pair from the café
into the museum hallway, letting the table fall behind them. A reverse angle
shows the public exit ahead. On “I'll see you later” at 52:12.420, carry the
last exchange across the threshold and hold outside through the recording's
tail. The museum, patrons and route are visual staging around the recorded
dialogue. [Stage 3 panel and motion study](../../sessions/20261124.moebius_style_transfer_stage_3.md)

### Star Girl's three perspectives in the vertical edition

Star Girl is one woman with three ways of looking at Bon Bon. Keep her face,
voice and place at the table continuous. Draw on Anna May Wong's stillness
and give the costumes the graphic silhouette of a Vogue fashion portrait.
Let a line of dialogue change who controls the gaze.

| Recording time | Perspective | Action and framing |
| --- | --- | --- |
| Opening | Veiled Editor | A silver-edged finger wave, black satin column and a small net veil frame one eye. She looks up from her tea as Bon Bon reaches the table. Hold the space between them. |
| 08:03.920 | After-Hours Photographer | On “I don't look in people's eyes,” she looks through a rangefinder. The ivory dinner jacket and low camera strap make the turn visible in a two-shot. |
| 17:48.980 | Spider in Silk | The talk turns to AI image models. Four dark opera-coat panels give her an almost arachnid outline. Show her shoulders and the fan of fabric. |
| 23:16.240 | Veiled Editor | On “this feels like a fresh start,” the veil returns. She lets Bon Bon finish before she gestures. |
| 37:40.340 | After-Hours Photographer | “Let me see you back” motivates a reverse angle over the camera. The gallery entrance sits in her line of sight. |
| 48:35.220 | Spider in Silk | “Do you like my coat?” She stands. Give the pleats room to open and keep both pairs of feet in the hallway shot. |
| 50:40.680 | After-Hours Photographer | The question about having a photo taken brings the rangefinder back for a walking portrait. |
| 52:12.420 | Spider in Silk | She crosses the public threshold with Bon Bon on the farewell. Hold the coat and ears together in silhouette. |

One visitor or group enters every **20–40 seconds** while the pair occupy the
café. Singles, pairs and occasional trios mix humans, animals, guilloché
figures and localized tracking glitches. A group counts as one entrance.
Stage the pass behind the table and give the listener time to notice it.

Model Bon Bon's whole silhouette on the attendant in archive page 47. The
second panel supplies the rounded blouson, rolled collar, broad sleeves,
cuffs and hands. The third supplies the straight trousers and broad,
three-toed feet. Adapt the connected limbs, grounded stance and staggered
walking composition from *Here Lies Trouble*. The near sleeve overlaps the
torso as Bon Bon reaches for the cup. In the gallery, the weight settles over a
planted foot before the other swings through. Bella voices Bon Bon and Heart
voices Star Girl through all three perspectives.

## Production fit (preliminary, v1-deepseek pass)

Assessed against the May 2026 network needs
(`resources.static/production-fit/2026-05-production-needs.json`); see
`resources.static/production-fit/duotone-111-01-production-fit.md`.

- STRONG: Netflix (voice-driven character drama, unconventional romance,
  grounded genre).
- MODERATE: Apple (grounded sci-fi + big hook), Hulu (propulsive joy,
  romance).
- WEAK-MODERATE: FX, Peacock, Starz, Onyx Collective.
- WEAK: HBO, HBO Max, Amazon, Paramount+, MGM+, ABC, CBS, FOX, NBC.
- CONFLICT: Disney+ (straight character drama / dark material no-flys).
- N/A: Paramount+ with Showtime (not buying).

## Audio direction

The released November museum cut uses the local Kokoro Bella and Heart performances. Workprint 2 will reuse those voices and conform the audio and captions to v5. The following was the August voice-audition brief. [V5 table read and voice pickups](../../sessions/20261206.video_project_duotone_workprint_2.md#v5-table-read-and-voice-pickups)

- Voice target: high-quality studio warm voice.
- Preference: the fal.ai improvements over the in-house baseline. The voice
  direction lands on the fal.ai voice path first; the local in-house path
  (MeanVC2 / Kokoro / Higgs TTS) remains the fallback.
- Compute: `ord` is available alongside `eureka` for the voice pass
  (ord: 32 cores, 125 GiB unified memory, Ryzen AI MAX+ 395).

## What this vertical might look like

_Open questions, references, and rough directions only — no constraints yet._

### Local animation components for the museum

Use the coat question at 48:35.220 as a ten-second test of the two performers.
Star Girl rises in the Spider in Silk coat while Bon Bon follows its hem.
Keep Bella and Heart on the episode clock. The next visitor arrives at
48:46.042, just past the end of this shot.

The local library follows the *Here Lies Trouble* production method. A
rank-eight MOSS adapter learns the museum ink from the selected *Depressed
Hunter* pages and the ink-transferred noir gestures. The café, hallway and
exit use fixed sampling seeds. The cast, table, chairs, cups and passing
patrons each have their own layers. A floor pivot and two recorded foot
positions per walking pose let the same cast enter another room. Star Girl
keeps her registered face across her three wardrobes.
[Museum production notes](../../sessions/20261124.moebius_style_transfer_stage_3.md#local-museum-lora-and-the-coat-cue)

## Next iteration

For the December cut, time the hat exchange, the wait and Bon Bon’s return with the number first. Block the poodle’s later delivery against the two characters’ thanks. [Workprint 2 picture and audio handoff](../../sessions/20261206.video_project_duotone_workprint_2.md#next-picture-and-audio-handoff)

### August development sequence

Formality arrives by iteration, not by fiat. Later drafts fill in, in
order: episode template, segments, estimates, pilot options, gates, and
orchestration. The formal plan is the first artifact that requires all
six; every earlier stage is reviewed as-is and advances on explicit
KEEP.

This draft advances next by: publishing this plan draft for review on
plans.html, waiting for a KEEP/REVISE on the draft and the fit assessment,
and only then moving toward the fal.ai warm-voice pass on `ord`.
