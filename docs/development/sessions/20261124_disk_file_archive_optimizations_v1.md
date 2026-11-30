# Disk cleanup and local AAO archiving

**Rizal · November 24, 2026 · Disk cleanup and Gold migration record**

Rizal's `/home` has **433.76 GiB available (75% used)** after retiring its 17 verified AAO release copies. That retirement recovered **163.06 GiB**. The two earlier cleanup passes recovered 141.4 GiB. All 17 releases are on Gold, directly attached to Rizal and mounted read-only. The migration used **46.52 GiB of new release content** on Gold. Sizes below use binary GiB and TiB. Retirement receipt

## Gold migration status

Write verification finished at **17:51 PST on November 24**. All **24,875 release paths** matched their sealed inventories. The archive holds **14,143 distinct file contents**. All 61 dated Gold caches passed SHA-256 readback before linking, and each release cache path was verified to share its original Gold inode. The transfer copied **14,082** distinct release files totaling **49,951,790,870 bytes**. It also published 169 support files covering receipts, historical evidence and the 2026 Git recovery materials. On Rizal, the Gold archive is at `/mnt/gold/src/alpha60-results-aao`. Write verification receipt

After operator approval, Rizal remounted Gold read-only and verified both its mount flags and ext4 filesystem flags. The final readback **passed at 18:17 PST on November 24**. It checked the exact path inventory and byte lengths for all 17 releases, verified the SHA-256 of each distinct file, and confirmed every shared path referenced the expected inode. It also verified all 169 support files and both copies of the write-phase receipts. Final read-only verification receipt · Deposit catalog

A complete 2017 restore to a separate filesystem passed all 450 file checks. The Gold recovery materials reproduced the 2,083-file 2026 Git checkout at its pinned commit, with a clean working tree and a passing full, strict `git fsck`. The supervised readback completed after a shell interruption, reusing the verified checkout and starting the checksum pass afresh. The temporary restore workspace was removed. Restore test receipt

At **18:37 PST** the operator-approved retirement completed. A fresh SHA-256 pass matched all **24,875 Rizal files** to the deposit catalog before removal. After removal, every original payload directory was absent, and all 17 inventories, manifests and release markers were confirmed on read-only Gold. The local Git checkouts, reproducibility records, receipts and 2026 frozen source remain on Rizal. Workflows using the original payload paths require a restored copy or a read-only bind mount for a rerun. Retired paths and their Gold destinations

## Completed cleanup

At the initial survey, `/home` was 93% full. The largest checkouts measured 424.9 GiB for izzi and 322.3 GiB for cartofreako.

| Completed work | Recovered |
|---|---:|
| Cleared generated izzi example renders, GCC/Clang release build products, two downloadable Whisper models and application caches. The approved estimate was 32.3 GiB. | 32.2 GiB |
| Retired 11 unfinished cartofreako editions and preserved their run records and the active edition. | 72.0 GiB |
| Replaced 89 byte-identical legacy ocean grids with links to the frozen edition. Cartofreako opened all 91 grids, including both distinct 2026 files. | 22.4 GiB |
| Replaced 383 duplicate Setouchi cache files with links to verified read-only copies. | 5.70 GiB |
| Cleared 24 regenerable cartofreako map intermediates. | 3.46 GiB |
| Removed interrupted packaging scratch after verifying the completed v13 release. | 2.95 GiB |
| Removed 430 expanded World Cup files after checking every file against the retained archive. | 2.84 GiB |
| Removed 17 deposited AAO payload trees from Rizal after Gold readback and restore testing. | 163.06 GiB |

The first pass recovered 126.5 GiB and the second 14.9 GiB, bringing utilization to 84%. Immediately before and after AAO retirement, available space measured **270.69 GiB** and **433.76 GiB** respectively. Individual entries are rounded. The 136.1 GiB *Here Lies Trouble* tree contains the lossless episode master segments. A separate 13.2 GiB Alpha60 campaign checkout still serves reruns. Ocean edition pointer · World Cup archive · Episode segment manifest · Campaign checkout

## What the two 2026 directories hold

| Path on Rizal or attached Gold | Size | Role |
|---|---:|---|
| `/home/bkoz/src/alpha60-results-2026/` | 38.33 GiB | Public Git and GitHub Pages checkout. It holds history, day/week/cumulative results and site assets. The release cites published revision `a18d6a58`. |
| `/home/bkoz/src/alpha60-results-2026.aao/` | 20.52 GiB | Packaging history and source on Rizal after retirement of both release payloads. |
| ↳ `revision-2/results-source/` | 20.51 GiB | A frozen, release-specific Git checkout containing 10.36 GiB of checked-out data and 10.16 GiB of Git storage. The release pins its own commit, `739b8052`. |
| ↳ `revision-2/state/` | 1.53 MiB | Source ledger, validation results, upload receipt, replacement contract and archive invoice. |
| ↳ `revision-1/` | 76 KiB | Local predecessor records. |
| `/mnt/gold/src/alpha60-results-aao/2026/revision-2/data/` | 88.40 GiB logical | The file tree delivered to Berkeley's Active Archive. Each relative path becomes an object name under `adekosnik-bucket01/alpha60-results/2026/`. |
| `/mnt/gold/src/alpha60-results-aao/2026/revision-1/data/` | 7.89 GiB logical | The deposited predecessor that revision 2 replaced at the same remote prefix. |

The 88.40 GiB release covers **98 titles** and **2,147 objects** totaling **94,917,991,507 bytes**. The 61 dated research cache archives account for 78.05 GiB. The other 10.35 GiB includes 1,492 weekly maps, 196 cumulative maps, 392 JSON products, the title inventory and release documents. Of the 2,081 data files in the frozen source, 1,868 match Rizal's public checkout at `c37f51f6` by path and Git blob ID. The frozen source also contains the 129,878,272-byte *Spider-Noir* cumulative BTIHA map that the public checkout omits. The release record on Gold is `/mnt/gold/src/alpha60-results-aao/2026/revision-2/data/release.json`. Public results index · Source ledger

Berkeley's November 21 receipt records a full download verification at 19:27:46 UTC. On November 24 all 2,145 local payload checksums passed, and the manifest and completion-marker hashes matched the receipt. A fresh public endpoint request timed out, so November 21 is the latest confirmed remote readback. AAO upload receipt

## Gold storage accounting

I counted each deposited revision using its manifest, completion marker and exact local path inventory, then grouped files by SHA-256 and byte length. All **24,841 local manifest payload entries** passed checksum verification. The table's path counts also include each revision's manifest and completion marker.

| Year | Deposited revisions on Gold | File paths | Logical GiB | Unique GiB within year |
|---|---|---:|---:|---:|
| 2017 | 1 | 450 | 0.39 | 0.39 |
| 2018 | 1 | 508 | 0.64 | 0.64 |
| 2019 | 1 | 734 | 1.32 | 1.32 |
| 2020 | 1, 2 | 1,928 | 2.83 | 1.42 |
| 2021 | 1, 2 | 3,029 | 5.95 | 3.02 |
| 2022 | 1, 2 | 2,612 | 4.05 | 2.06 |
| 2023 | 1, 2 | 3,289 | 7.88 | 3.96 |
| 2024 | 1 | 1,850 | 8.57 | 8.57 |
| 2025 | 1, 3, 4 | 6,835 | 35.09 | 11.83 |
| 2026 | 1, 2 | 3,640 | 96.29 | 91.36 |
| **All years** | **17 releases** | **24,875** | **163.02** | **124.57 across all years** |

The legacy 2025 revision 1 came from `alpha60-results-2025.aao/data/` and now lives under Gold's `2025/revision-1/data/`. Its manifest, marker, object count and byte total match the predecessor in the revision 3 upload receipt. Of the 16 numbered upload receipts, 12 record full download verification. The revision 2 receipts for 2020–2023 record standard verification. The 2017–2019 `reproducibility/` trees repeat their respective deposited payload manifests and carry independently timestamped markers. Keep these markers and their validation evidence with the support records. 2025 predecessor receipt

| Gold sizing | Result |
|---|---:|
| Distinct file contents across all releases | 14,143 hashes · 124.57 GiB |
| Repetition eliminated across release paths | 38.45 GiB |
| Existing dated Gold archives eligible for reuse | 61 hashes · 78.05 GiB |
| New release content written to Gold | **14,082 hashes · 46.52 GiB** |
| Extra content to preserve every predecessor beyond the ten latest annual releases | 623 hashes · 3.03 GiB |

During the survey, all 61 expected files were present under `/mnt/gold/src/alpha60-samples-cache.gold/` at their recorded paths and sizes. The smallest, median and largest passed a 6.88 GiB sample readback. Before migration, the full **83,801,547,260 bytes** across all 61 passed SHA-256 verification against the ledger and release manifest. The 46.52 GiB estimate proved exact to the displayed precision and excludes directory entries and support records. At the survey, Gold had **5.12 TiB** available and Shotwell **1.75 TiB**. Shotwell's corresponding cache directory yielded zero matches by recorded relative path and size. Full Gold cache readback

## Migration plan for Gold directly attached to Rizal

The migration read its source files from Rizal's `/home`. During the survey, Rizal accessed Gold through Eureka's read-only NFS export at `/mnt/gold`. By 17:34 PST on November 24, Rizal had unmounted the share. Both `mnt-gold.mount` and `mnt-gold.automount` were inactive, and the host mount table had no entry for `/mnt/gold`.

For this consolidation, the operator attached Gold to **Rizal** and supplied a writable local mount. The 61-file preflight used read access and completed before the first archive write. All releases were staged in one write window under `/mnt/gold/src/alpha60-results-aao/<year>/revision-<n>/data/`. Each directory opens as an ordinary AAO release tree. The approved final remount set the local ext4 filesystem read-only. Line 17 of Rizal’s `/etc/fstab` still names Eureka's NFS export for `/mnt/gold`, so verify the live device and filesystem UUID after a reboot. Recorded Gold topology

1. **Prepare the host handoff with the operator.** Quiesce Gold users and its NFS clients, release Rizal's NFS automount, and have the operator safely unexport, unmount, lock and disconnect Gold on Eureka. Attach and unlock it on Rizal. Obtain human approval for the local read-only mount. Verify the mount source is the local ext4 filesystem with UUID `4918a6ec-c0a4-4de8-9ae8-53212cc0d7a3` and record Rizal as its sole owner for the transfer.
2. **Prove which files already exist.** While Gold is read-only, hash all 61 candidates and compare sizes and SHA-256 values with the sealed manifests. Index verified Gold paths by hash and size. Record the exact paths and bytes still to transfer. Gold's dated caches can share inodes with an AAO tree when writers publish future changes by atomic file replacement. Treat each shared inode as immutable. Give any file with in-place writers its own verified archive copy. Gold installer
3. **Pilot 2026 revision 2 in a human-approved write window.** Under a private staging directory on Gold, create same-filesystem hard links for verified duplicates. Copy each missing content once from Rizal to a temporary regular file, verify its length and SHA-256, then publish it atomically. Link subsequent identical release paths to that inode. Preserve original filenames, manifests and markers. The pilot needs about **10.35 GiB of new content** if its 61 caches match. Both 2026 revisions together need **13.31 GiB**. Keep staging records outside each sealed `data/` tree and resume interrupted work from verified entries.
4. **Verify, seal and read back.** Compare the exact path set, all manifest hashes, marker hash, object count and byte total before publishing each revision. An existing revision with conflicting content requires operator review. **Returning Gold to read-only requires explicit human approval.** Have the operator perform that transition on Rizal, confirm the mount flags, then reread the sealed files from Gold and save the receipt on Rizal. On interruption, preserve the source and staging inventory and coordinate the same human-approved return to read-only.
5. **Roll out and test existing tools.** After the pilot passes, use the same procedure for the other deposited revisions. Keep small receipts and provenance on Rizal and copy them to a support directory on Gold. Test a restore at the paths used by the packaging tools. Where continuous access on Rizal is needed, a read-only bind mount can expose each verified Gold `data/` tree at its original path while its sibling `state/` stays writable. Confirm Gold's identity and release marker before any future packaging run.
6. **Reclaim Rizal space after readback and restore.** Following explicit operator approval, all 17 release trees were retired. Gold holds the 3.03 GiB of predecessor-only content and the manifests. A future stand-alone Shotwell backup of every release would take about 124.57 GiB plus metadata.

## Simplifying the 2026 support snapshot

The release verifier reads a clean Git checkout at its pinned commit and accesses ordinary working files. A local Git repack was interrupted when the work moved into study mode. The snapshot then verified clean with its original 2,090 loose objects and zero packs. The support snapshot contributed **0 GiB** to the completed cleanup. Release verifier

Gold now preserves this source using the deposited payload and a small recovery directory. All **2,083 tracked file contents** are recoverable byte-for-byte from the AAO payload, including `COPYRIGHT` and `LICENSE`. Their Git blob IDs match the pinned source tree. The recovery directory stores **six trees and one parentless commit totaling 139,289 raw bytes**, the branch and HEAD mapping, a path/mode/blob inventory, and the restore script. The reconstruction maps snapshot `data/<path>` to release `<path>` and keeps the two license paths at the root. On Gold, the recovery files are under `/mnt/gold/src/alpha60-results-aao/support/2026/revision-2/source-recovery`.

The restore test reconstructed the checkout in an empty directory on Rizal. It reproduced commit `739b8052a76c9d229f6b6b7d5efaeb72a4afc416` and data-tree ID `814060035addcb193b0b95a5566561d4838804b9` and passed `git fsck --full --strict`. At 18:13 PST the existing Alpha60 verifier passed against that checkout and the 88.40 GiB release on read-only Gold, including 1,688 gzip integrity checks and 393 parsed JSON files. The original 20.51 GiB checkout is separate from the 163.06 GiB release-tree estimate. The restore script is `/mnt/gold/src/alpha60-results-aao/support/2026/revision-2/source-recovery/restore-source.py`. Package validation receipt
