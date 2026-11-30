# situationshipin.space: repair, purpose, preservation and five futures

Status date: **2026-11-17**. This record separates the implemented website repair
from proposed architecture and archival work. Companion reports cover
[fal production and pricing](20261117.fal.ai_stage_4.md) and
fal career fit.

## What the site is for

Treat situationshipin.space as **a review room for works in progress**, with
stable links suitable for collaborators and portfolio conversations. It joins
four activities: viewing current work, reviewing plans, gathering visual
feedback, and preserving the connection between an opinion and the exact
artifact that prompted it.

The site currently mixes that purpose with a technical experiment catalog,
style-reference classifier, location scout and project-proposal form. Those
are useful capabilities, but visitors should first understand the project,
what is ready to inspect, what feedback is needed and where that feedback goes.
Internal generation classes and host/model details belong in expandable
provenance or the workflow diagrams.

The recommended near-term architecture is **a static project portal, a separate
durable media archive, and explicit GitHub review handoffs**. Add an authenticated
shared-review service only when actual collaboration needs justify operating it.

## The failure and the repair

The site was serving pages and files, but the shared browser catalog failed
before it could render. An audio-only record added October 30 had no image
width/height. `validateCatalog()` in `assets/js/review.js` required those fields
on every item except plans and indexes, so it threw **“Catalog item is missing:
width, height.”** The same catalog drives Plans, Proofs and Style, giving one
metadata mismatch a site-wide effect.

The static publication checker already accepted this legitimate audio item.
Its success therefore did not imply that the browser accepted the same data.
This was a gap between two validators, not evidence that hundreds of media
files had disappeared. A second defect sent direct MP3/MP4 files into image
preview elements, producing broken thumbnails after the catalog loaded.

Implemented repair:

- Audio entries no longer require invented image dimensions; visual entries
  still require their dimensions and all entries retain identity/hash checks.
- Audio and direct video entries receive labeled links to their review pages;
  image and filmstrip previews retain image behavior.
- The **Workflow, hardware & local models** and **Here Lies Trouble — current
  review** cards now live under **Featured proofs** on [Proofs](https://situationshipin.space/proofs.html).
- [Plans](https://situationshipin.space/plans.html) has current HLT production,
  public video and complete-audio links. It distinguishes full local delivery
  from the shorter published video. An **Include earlier plans** control exposes
  superseded plans while keeping the default view current.
- The five main pages have shared navigation. The homepage explains the review
  room and the browser-local feedback behavior in plain language.
- Search includes artifact IDs and media kinds, so an ID copied from a review
  link can find its catalog entry.
- The proposal flow now describes manual maintainer review. It no longer
  promises that submitting or approving an issue automatically creates a
  project or starts production; the inspected repository had no such automation.
- CI now runs the new browser-logic regression tests alongside the existing
  publication/provider tests. The build manifest includes the new test file,
  and the README reflects current production and review status.

Repair commit:
[`aa12f0b32199e22aa4d0a9030774f420e71fd7bd`](https://github.com/bdekoz/situationshipin.space/commit/aa12f0b32199e22aa4d0a9030774f420e71fd7bd).
It was applied atomically to the current remote `main`, based on
`99f3696f3346189a1458bc355b9c85159f5ea329`, after checking for concurrent changes.
The old August local checkout was not used as the publication source.
[Deployment run](https://github.com/bdekoz/situationshipin.space/actions/runs/44154578011).
After live verification, the clean local checkout at
`/home/bkoz/src/situationshipin.space` was fast-forwarded to `aa12f0b`; its working
tree was clean at that point. The later full-film publication supersedes this
revision; its commit and verification are recorded below.

**Live verification completed:** the deployment succeeded, and the public
homepage, Plans, Proofs, JavaScript and build manifest returned HTTP 200 with
bytes matching the tested repair. Chrome repeated the main-page and catalog
checks against the live domain without JavaScript or HTTP failures. The HLT
video players reported 103 seconds at 720 × 1280; the full-audio player reported
3,155.375 seconds, with no media errors. The linked public MOSS guide also
returned HTTP 200 and contained the current full-film/review status.

### Initial repair validation, before full-film publication

| Check | Result before publication |
| --- | --- |
| Original browser validator against actual catalog | Reproduced the audio width/height exception |
| New regression file | Seven cases cover actual catalog validity, audio dimensions, required visual/identity fields, duplicate IDs, media previews, archive visibility and exact-ID audio search |
| `node --test scripts/*.test.mjs` | Three test files passed, including existing publication and provider-staging safeguards |
| `node scripts/check-review-site.mjs` | All 865 unique catalog items verified; publication checks, references, bounded payload, code hashes and category isolation passed |
| Internal HTML link/asset audit | 1,179 publishable HTML files; 9,337 local references; zero missing file targets, resolving URLs as the browser does |
| Chrome desktop/mobile | Home, Proofs, Plans, Style and Locations loaded; no JavaScript errors or failed HTTP responses on the checked flows; no horizontal overflow at 390 px |
| Catalog behavior | 51 visible proofs; 8 current plans, 9 with earlier plans enabled; 801 style references; audio searchable by exact ID |
| HLT review routes | Hub, video review and full-audio review returned successfully |
| Visual inspection | Homepage mobile, Proofs desktop and Plans mobile inspected after the changes |

The file audit checks local destinations, not every external site or every
fragment identifier. The browser checks exercise important routes and controls,
not every possible review/export/import interaction. Existing publication tests
remain separate from creative acceptance. A future continuous browser smoke
test is still recommended below; today's Chrome run was an explicit repair
validation, while the new VM/browser-logic tests are committed to CI.

## Full-film, plans and diagram follow-up

The later owner request adds the complete local MOSS film to Proofs and brings
Plans up to the actual Stage 5 production record. Site commit
[`e693e1d55041cedd54b81530781e5e55d4c15657`](https://github.com/bdekoz/situationshipin.space/commit/e693e1d55041cedd54b81530781e5e55d4c15657)
publishes these changes from Izzi source commit
`3d8e8505529bc019a5374ebbbcddef4bc2ab8b29`.

- The latest complete local delivery is November 1 `episode-v1`: **52:35.375**
  of picture, rather than an exact 55 minutes. Its new 720 × 1280 review copy
  retains all 75,729 frames at 24 fps and the unchanged AAC audio. The 1080 ×
  1920 production master remains in local production storage.
- The 579,286,761-byte video is a versioned
  [GitHub release asset](https://github.com/bdekoz/situationshipin.space/releases/tag/hlt-local-full-20261117).
  The review page plays that asset directly and offers 800 English subtitle cues.
  The catalog records its release tag, asset ID, exact source/proxy hashes and
  GitHub's matching uploaded-file digest. External video has its own validated
  contract; the Pages size limits remain unchanged.
- Plans now includes readable, source-bound copies of
  `20261030.local_rendering_exploration_stage_5.md` and its durable workflow,
  with original Markdown downloads. Both include the later full-delivery work.
  Historical entries remain available; publication date alone does not promote
  an older production plan into the current workflow.
- [Compute software review #82](https://github.com/bdekoz/situationshipin.space/issues/82)
  is addressed by republishing all three active diagrams. The software map now
  shows CPU replay, MOSS appearance and SAM extraction, with completed fal
  canaries distinguished from proposed model comparisons. Hardware inventory
  observations keep their October 27 date.

Preparation checks passed: **20 tests**, **868 catalog items**, **1,184
publishable HTML files / 9,378 local references / zero missing targets**, plus
Chrome playback at 0, 1,575 and 3,150 seconds, all 800 subtitle cues and mobile
layout checks. The deployment succeeded; the live browser checks also passed,
and ten public files matched the tested commit. Issue #82 was closed after
verification. The exact publication and live verification are recorded in
[the follow-up record](20261117.workflow_diagrams_and_hlt_review.md).

This implements a first separation of large review media from the static Git
tree. A GitHub release copy is **not a recovery archive for the production**:
the frozen artwork, masks, audio, configuration, lossless segments and restore
recipe still need independent verified copies. Release assets can also be
deleted or replaced by a maintainer; pinned identity and hashes detect a
mismatch but do not prevent one. Add a scheduled availability/range-request
check for the video origin, and retain a second verified recovery copy.

## What is current on the public site

| Visitor need | Stable link | Accurate status |
| --- | --- | --- |
| Current published HLT video | [Complete local film review](https://situationshipin.space/review/here-lies-trouble-local-full-20261117/) | Full 52:35 MOSS/CPU film; 720 × 1280, 24 fps, unchanged audio and optional captions; full-film human review open |
| Earlier cloud comparison | [Provider-sequence hub](https://situationshipin.space/review/here-lies-trouble-stage-4/), [video review](https://situationshipin.space/review/here-lies-trouble-stage-4-video-20261026/) | Earlier 103-second provider sequence; retained for comparison |
| Complete dialogue | [Fourth-draft audio](https://situationshipin.space/review/here-lies-trouble-draft4-complete-audio-20261030/) | 52:35 audio-only listening proxy |
| Script | [Canonical fourth draft](https://situationshipin.space/review/here-lies-trouble-fourth-draft-20261026/) | 191 speaking turns, four voices; replaces older drafts for current production |
| Local film status | [Public MOSS/local-animation guide](https://bdekoz.github.io/izzi.public/docs/visual_workflow/tool_moss_local.html) | Complete 52:35.375 local film technically delivered November 1; opening-v7 approved; full-length human audiovisual review open |
| Diagrams and broader evidence | [Proofs](https://situationshipin.space/proofs.html) | Workflow and HLT featured links, then the searchable artifact catalog |
| Current work and proposals | [Plans](https://situationshipin.space/plans.html), [Stage 5 record](https://situationshipin.space/review/here-lies-trouble-local-stage5-record-20261117/), [durable workflow](https://situationshipin.space/review/here-lies-trouble-local-stage5-workflow-20261117/) | Current full-delivery records first, followed by proposals and earlier plans |

The initial 865-item audit found no complete local-film video. The follow-up
adds it and the two Stage 5 records, bringing the catalog to 868. Keep “current
published video” and “latest locally delivered film” as separate project fields
even when they refer to the same production result.

The follow-up validator measures **279,495,371 bytes, about 266.5 MiB**, of review payload
against the repository's **272 MiB total / 16 MiB per-file** policy. That leaves
about **5.5 MiB** of headroom, plus **579,286,761 bytes** served separately from
the release origin. These are this project's bounds, not a statement
of GitHub's platform limits. The UI's smaller “Payload” sum covers catalog item
bytes rather than every companion file; label that scope more clearly in a
future metrics pass. Continuing to raise the site bound for each new full-length
asset is not a durable storage design.

## Explain it to someone other than bdekoz

Suggested introduction:

> This is a review room for Izzi films, images and production plans. Open Proofs
> to see published work, Plans to see what is being developed, or Style references
> to compare visual directions. Open an item and describe what works or needs
> changing; timestamps help with video and audio. Your notes stay in this browser.
> Download them to keep or share a copy, or prepare a GitHub issue for public
> discussion. A review opinion is recorded separately from a production or
> publication decision.

| Visitor | First useful task | What they need to see |
| --- | --- | --- |
| Curious viewer or fal engineer | Watch HLT and understand its production | One current demo, its duration/provenance, a short workflow and known limitations |
| Creative collaborator | Give actionable feedback on a named revision | The media, questions under review, timestamps, save/export state and a clear return path |
| Contributor | Propose or fix one scoped change | A project summary, current issue, acceptance criteria and relevant implementation evidence |
| Maintainer | Decide, publish and preserve a revision | Artifact hashes, lineage, review decisions, build/deployment checks and archive status |
| Future restorer | Recover the work without the original workstation | A complete inventory, reconstruction dependencies, verified copies and a tested procedure |

Use labels such as **Published preview**, **Local delivery**, **Needs review**
and **Earlier version** near the relevant item. Keep technical verification,
human acceptance and permission to publish as separate facts. For a new visitor,
“Completed” should say whether it counts their local review decisions or the
project's production milestones. Replacing overloaded metrics is a proposed
follow-up, not part of the current catalog-data migration.

## Saving and archiving data off the rendering disk

There are three different records to protect: source/production assets,
published derivatives, and human review decisions. A browser draft, a Git clone,
and a provider download URL cover different subsets. None alone restores the
whole project.

| Data | Durable home to adopt | Public site role | Retention proposal |
| --- | --- | --- | --- |
| Code, schemas, scripts, small manifests, captions and approved decision records | Versioned Git repository plus a separate repository backup | Publish only needed navigation/provenance | Retain released versions and their dependencies |
| Canonical PCM, original provider clips, selected PNGs/masks/poses, routes and lossless segments | Private object archive or independent host, with checksummed inventory and another recovery copy | Small review derivatives and stable archive pointers where appropriate | Retain accepted production inputs and delivered masters; copy/verify before local cleanup |
| LoRA checkpoints, base-model revision references, trainer/runtime pins and curated dataset | Versioned private training archive; preserve exact weights needed for future editing when permitted | Describe model provenance, not expose credentials or private training data | Keep accepted checkpoints and the ability to reconstruct the training environment; distinguish editing from frozen-film replay |
| Provider request/response receipts, prompts, billed units and rejected candidates | Job ledger plus object archive | Summaries useful for review and cost analysis | Keep receipts and rejection reasons; use an explicit retention period for bulky rejected media |
| Reviewer choices and notes | Exported, versioned JSON; later a committed decision package or shared service | Local editing and deliberate export/issue preparation | Preserve exports when a review is handed off; browser storage is a draft cache |
| Thumbnails, proxies, contact sheets and generated HTML | Rebuildable publish bundle plus source identifiers | Fast viewing and stable links | Recreate when possible; keep exact proxies associated with historical review decisions |

The current [full-production record](20261030.local_rendering_exploration_stage_5_durable_workflow.md)
reports **no independent-host backup**. This investigation did not establish one
and did not upload the production archive. That is an open recovery risk, not a
claim that files are missing. A folder on another disk in the same workstation
does not protect against all host failures, and a repository backup does not
capture ignored output trees.

Recommended archive procedure:

1. Produce an inventory rooted at the delivered candidate: each file's relative
   name, role, bytes, SHA-256, dependencies, source revision and access class.
   Include dependencies referenced from an earlier approved prefix; copying
   only the newest candidate directory may omit them.
2. Separate **replay** dependencies from **future editing/retraining** dependencies.
   The frozen film can replay from saved artwork, masks, controls, audio and
   code without running MOSS or SAM. Editing may need the original clips,
   checkpoints, datasets and pinned inference/training environments.
3. Copy accepted material to an independent host or private object store using
   content-addressed paths, such as `objects/sha256/<hash>`. Keep a project
   manifest that maps meaningful names to those objects. Encrypt private
   archives and record how authorized maintainers recover access.
4. Verify downloaded sample objects and the full inventory before marking a copy
   complete. Prefer a second recovery copy with separate failure exposure.
   Do not delete local originals merely because an upload command exited zero.
5. Restore a known chunk in an empty directory on another host, verify its
   dependencies and checksums, and compare decoded pixels/PCM with the recorded
   output. Also test retrieval of the ordered 257-segment manifest. Record
   time, missing dependencies and the exact archive version.
6. Only after a successful restore, adopt a retention/lifecycle policy for large
   regenerable intermediates and rejected trials. Keep manifests and acceptance
   decisions even when a disposable candidate's media expires.

S3 is one possible implementation, consistent with the résumé's existing
experience. [S3 Versioning](https://docs.aws.amazon.com/AmazonS3/latest/userguide/Versioning.html)
retains object versions and supports recovery from accidental overwrites or
deletes; it must be enabled and each full version incurs storage cost.
[Object Lock](https://docs.aws.amazon.com/AmazonS3/latest/userguide/object-lock.html)
adds retention protection to specified versions. Use it only with an intentional
retention policy; content hashes by themselves do not prevent deletion. These
are proposed capabilities, not configured buckets or a provider selection.

Estimate archive cost from **stored GB-months + retained versions + requests +
retrieval + outbound transfer**, after inventorying actual files and deciding
which copies must stay immediately available. No storage price or budget is
asserted here without a selected region, storage class, retention period and
measured size. Keep the public proxy origin separate from private originals;
an expiring signed delivery URL should not become the sole permanent citation.

## GitHub should track work and decisions explicitly

The current site saves review drafts locally and prepares a public GitHub issue
with artifact identities and an export package. Users still review and submit
the issue on GitHub. That is a useful boundary. It should become a deliberate
handoff from evidence to a task, rather than an implied production trigger.

This handoff already has working precedents. [Review #18](https://github.com/bdekoz/situationshipin.space/issues/18)
records timestamped `REVISE` feedback with source/proxy hashes and is referenced
by later local render scripts. [Voice review #27](https://github.com/bdekoz/situationshipin.space/issues/27)
records `KEEP` but remains open. [Review #50](https://github.com/bdekoz/situationshipin.space/issues/50)
requests an encoding revision and is also linked from production code. These
examples show that artifact feedback already drives work; they also demonstrate
why issue open/closed state cannot substitute for the review decision.

Proposed flow:

```mermaid
flowchart LR
    View[Named project and artifact revision] --> Draft[Browser draft]
    Draft --> Export[Versioned JSON export]
    Export --> Issue[User submits issue with review package]
    Issue --> Triage[Maintainer scopes work and acceptance criteria]
    Triage --> Change[Code or production candidate]
    Change --> Evidence[Checks and reviewed artifact hashes]
    Evidence --> Decision[Recorded maintainer decision]
    Decision --> Publish[Versioned public preview and archive manifest]
    Publish --> View
```

Today, artifact feedback targets `bdekoz/situationshipin.space`, while the new
project-proposal form targets `bdekoz/izzi`. Keep existing review URLs and issue
history. For future work, use an `izzi` implementation issue for production/content
changes and a site implementation issue for website defects, cross-linked from
the original review. A project-level issue can collect smaller
tasks for review, archive, rendering and publication. GitHub supports labels,
assignees, milestones, projects and issue/sub-issue relationships; select only
the fields that help this small workflow.
[GitHub Issues documentation](https://docs.github.com/en/issues/tracking-your-work-with-issues/learning-about-issues/quickstart).

A proposed review handoff record should contain:

```yaml
schema_version: 1
project_id: here-lies-trouble
artifact_id: <exact catalog identity>
artifact_sha256: <bytes actually reviewed>
catalog_revision: <catalog hash or Git commit>
reviewer_label: <voluntary display label>
decision: REVISE
time_range_seconds: [12.0, 18.0]
note: <what the reviewer observed>
requested_change: <specific next action>
issue_url: <filled after submission>
supersedes_review: <optional prior review identity>
```

This is a proposed durable contract, not a claim that the current export already
has this exact schema. Preserve original imports and validate their schema/hash
before applying them. If the artifact changes, flag the review as referring to
an earlier revision rather than silently attaching it to new bytes. Merge
independent reviewers' records without overwriting one another. A display label
does not authenticate a reviewer or confer release authority.

Suggested labels are `site-bug`, `review-needed`, `needs-changes`, `archive`,
`production` and `ready-to-publish`, with acceptance recorded by the responsible
maintainer. A closed issue alone should not mean a film is approved: closure
may mean duplicate, obsolete or intentionally declined. Copy the final decision,
artifact hash and evidence links into a versioned decision record before
publishing. No issues or new automation were created during this investigation.

## Five improvements or alternative architectures

These are choices that can be combined in stages, not five simultaneous rewrites.

| Option | Shape and benefit | Cost/tradeoff | Choose when |
| --- | --- | --- | --- |
| **1. Harden the static project portal** | Keep GitHub Pages; build clear project summaries and current/earlier-version navigation from a canonical manifest; render essential links in HTML; validate one media contract in build and browser | Lowest operating burden. Build tooling and schema discipline still matter; browser drafts remain local | **Now.** It fixes the observed failure mode and gives a new visitor a clear starting point |
| **2. Static portal + independent object archive** | Git stores code/manifests, object storage holds immutable originals and large media, the portal serves selected proxies through stable links | Storage, transfer and restore operations require an owner; public/private access and lifecycle policies must be explicit | **Started for review media:** the full-film proxy is a separate GitHub release asset. Independent production archival and a restore drill remain next |
| **3. GitHub-centered review workflow** | Versioned review exports become scoped issues; issue/PR evidence resolves into committed decisions and project status | GitHub is good for engineering collaboration but can be unfamiliar to creative reviewers; manual/private export remains useful | As soon as feedback needs a dependable next action and more than one person must track it |
| **4. Small authenticated review service** | Add an API and SQLite/Postgres-backed review records, accounts, timestamp comments and shared state; keep public media delivery simple | Adds authentication, permissions, deployment, migration, backup and moderation work. A database creates another recovery obligation | When repeated cross-device/multi-reviewer sessions make manual exports a measured bottleneck |
| **5. Portable, local-first project bundles** | Export a self-describing bundle with manifests, chosen previews and review history; an offline viewer queues feedback for later import/sync | Large bundles, sync conflicts and schema compatibility need design; local storage still needs backups | For installations, low-connectivity review, long-term preservation or collaborators who should not need a hosted account |

For option 1, “current” should be an explicit project pointer, not simply the
largest `added_at` value. A project manifest could name `published_preview`,
`local_delivery`, `current_plan`, `review_questions` and `archive_manifest`.
The catalog then becomes a detailed view of the same records instead of a
second manually maintained status system.

For option 2, retain the current URLs as stable review entry points while moving
future bulky assets out of Git. Verify range requests, content types, download
behavior and integrity when introducing a separate media origin. Avoid breaking
historical feedback by reusing a mutable URL for different bytes.

For option 3, standardize the existing review-to-change loop with a good issue
template and complete the next collaborator handoff end to end. Automate
repetitive metadata transfer only after the contract is clear. An issue comment
should not automatically spend provider
credits or publish a new creative asset.

For option 4, define the shared-review need first: who can read a private draft,
edit their notes, resolve a thread and approve publication? If those answers
remain simple and review traffic is low, options 1–3 are sufficient.

For option 5, make the bundle format useful even without a new desktop app:
manifest JSON, plain HTML, standard image/audio/video files and documented
imports. Include only the media needed for the intended review or restore task.
Offline previews and a production reconstruction archive are different bundles.

## Keep the site from regressing

| Stage | Required behavior | State after this repair |
| --- | --- | --- |
| Catalog contract | Type-specific requirements: audio duration/codec as appropriate, image dimensions, video dimensions/duration, plan/index links; common stable identity and hashes | Audio exception and actual-catalog browser tests implemented; a fully shared typed schema remains proposed |
| Unit/contract CI | Run actual frontend validation against the full published catalog, including a newly introduced media type | Implemented in `scripts/review-catalog.test.mjs` and the deployment workflow |
| Static publication check | Check referenced assets, bounded payload, hashes, categories and publication state | Existing checker passed; retained |
| Browser CI | Load the built site, fail on console/network errors, assert nonempty expected categories, exercise filters/pagination and feedback save/export/import | Manual Chrome checks completed here; continuous browser CI still to add |
| Built-site link audit | Resolve local URLs, wrappers and assets; separately test critical external links and anchors | Full source-HTML destination audit completed here; add it as a repeatable CI/build step |
| Deployment verification | Confirm deployed commit and live main pages/catalog/media, not only a successful upload job | Completed against the live domain for this repair; make it a standard release step |
| Operational check | Detect empty catalogs, failed key links and expired/missing media origins | Proposed periodic checks; no scheduler installed |
| Recovery | Preserve a known-good release and practice restoring production dependencies from off-host copies | Git history exists; independent full-production restore remains open |

Keep a static featured-project link reachable even when catalog JavaScript
fails. A future error panel should explain the failure and offer these direct
links. Do not silently drop an invalid item and imply the catalog is complete:
CI should block invalid releases, while the live site should provide a readable
failure state and access to unaffected published work.

For release rollback, record the previously deployed commit and build manifest.
If a later code-only change breaks rendering, revert that change and redeploy
after the same checks. For mixed content/code updates, preserve newly published
artifact identities and browser review compatibility; blindly reverting the
whole catalog could strand feedback. The pre-repair October commit is evidence
of the incident, not a recommended functional rollback target.

## Ordered follow-up plan

| Priority | Work | Done when |
| --- | --- | --- |
| **P0 — completed** | Restore rendering; correct media previews; move cards; refresh Plans/navigation; add regression coverage; deploy and verify live | Main pages and HLT routes work on the deployed revision; live checks are recorded above |
| **P1 — preserve production** | Inventory delivered HLT dependencies, create independent copies and run a restore drill | A clean host can recover a known chunk and the complete segment manifest with matching checksums |
| **P1 — close release-test gap** | Add built-site browser and link checks, including storage-disabled behavior and review export/import | CI catches an audio/schema break and a missing key link before publication |
| **P2 — make status understandable** | Create a project summary manifest, clarify review-count labels, name requested feedback and current-vs-earlier revisions | A new visitor can identify what to watch, its status and how to return feedback without a verbal briefing |
| **P2 — make feedback actionable** | Pilot one issue/export/decision loop with a collaborator | The requested change, exact reviewed bytes and final decision remain traceable after a new revision |
| **P3 — expand only with evidence** | Select shared review service or portable bundles if observed needs require them | A concrete recurring problem justifies the additional operating work |

Track small, inspectable measures: successful catalog load; missing critical
targets; number of unexported review sessions at handoff; accepted artifacts
with verified independent copies; date/result of the last restore; and time
from submitted feedback to a recorded disposition. These are proposed operating
measures, not analytics currently collected from visitors. The site presently
has no visitor analytics or shared review account system.

The immediate repair restores the review surface. The next durable improvement
is protecting the production inputs and review decisions so that the film and
its meaning survive a workstation failure, a browser reset or a change of host.
