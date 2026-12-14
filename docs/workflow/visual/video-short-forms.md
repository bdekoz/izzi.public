# Vertical shorts from Zoom galleries

[Manual](../../../index.md) › [Workflows](../index.md) › [Visual](index.md)

Use `scripts/izzi-video-short-forms.py` to turn a gallery recording or an existing supercut into a 1080 × 1920 portrait master and a platform MP4. The cameras stay upright in **one column**. Choose `--areas 3` for three rows or `--areas 4` for four rows. Run the examples from the repository root. Standalone CLI

## Cut directly from the recording

This produces the 130-second Episode 3 canary in one video encode. The end time is exclusive. Times are relative to the supplied file and accept seconds, `MM:SS` or `HH:MM:SS`, including fractions.

```sh
episode='/home/bkoz/alpha60-podcast/alpha60 Podcast, Episode 3： Asian American Media [uY6-FWzyN3w].webm'
python3 scripts/izzi-video-short-forms.py --input "$episode" \
  --areas 4 --platform universal --begin 04:19 --end 06:29 \
  --output outputs/short-forms/episode-3-0419-0629-universal.mp4
```

The command writes two files using a single video encode.

| Output | Soundtrack |
| --- | --- |
| `episode-3-0419-0629-universal-source-audio.mkv` | The master stream-copies every source audio track, preserving the compressed packets, sample rate, channel layout and timing. The podcast retains its original stereo Opus. Whole packets that overlap a cut are kept, so the container can extend slightly past the last video frame. |
| `episode-3-0419-0629-universal.mp4` | The delivery copy carries the same encoded picture and the first soundtrack encoded as AAC-LC. The original mix gets no gain adjustment or time stretching. A recording without sound produces two video-only files. |

Omit `--output` to generate names containing the input stem, time range, camera count and profile under `outputs/short-forms/`. The CLI checks both files before replacing the destinations. Use `--length 130` as an alternative to `--end 06:29`. A fractional interval is rounded down to complete 30 fps frames.

## Convert an existing supercut

Use this route when the edit also needs a landscape master. The first command produces an accurately timed H.264/FLAC intermediate. The second processes its full video timeline, using the intermediate's own grid coordinates. [Supercut tiers and timing](supercut.md)

```sh
episode='/home/bkoz/alpha60-podcast/alpha60 Podcast, Episode 1： Game of Thrones, House of the Dragon, Knight of 7 Kingdoms [ADNVwVp5F68].mkv'
python3 scripts/izzi-supercut.py --input "$episode" --begin 05:00 --length 30 \
  --cut-number 1 --tiers 1080p --accurate --output-root outputs/short-forms/cuts
cut="outputs/short-forms/cuts/ssk.1080p/$(basename "$episode" .mkv)-cut-1-1080p.1.mkv"
python3 scripts/izzi-video-short-forms.py --input "$cut" --areas 3 --platform instagram \
  --output outputs/short-forms/episode-1-three-cameras.mp4
```

The portrait master preserves the audio **of the file supplied to it**. The `1080p` intermediate above contains FLAC. To carry the podcast's original Opus through both stages, select `--tiers orig` in the first command and use `outputs/short-forms/cuts/ssk.orig/<stem>-cut-1.mkv` as the input to the second. Stream copying cuts at keyframes, so inspect the actual start of that intermediate. For precise original timestamps and the original audio together, use the direct cut. FFmpeg's default accurate input seek decodes and discards the lead-in during video transcoding. [FFmpeg seek behavior](https://ffmpeg.org/ffmpeg.html#Main-options)

## Camera placement

| Input | Output from top to bottom | Row size |
| --- | --- | --- |
| Two upper cameras and one centered lower camera | Upper left, upper right, lower center | 1080 × 640 |
| Two-by-two gallery | Upper left, upper right, lower left, lower right | 1080 × 480 |

Each row fits the complete camera image, including a pair sharing a camera. Black padding fills the spare width or height. The tool samples the midpoint of the cut with FFmpeg's `cropdetect` to find the centered 16:9 gallery inside the encoded frame. If the sample is inconclusive, it uses the largest centered 16:9 rectangle and reports that choice.

Use `--grid WIDTH:HEIGHT:X:Y` to supply the active gallery in even source pixels. The sampled gallery in Episodes 1 and 2 measures `1728:972:96:54` in a 1920 × 1080 frame. Episode 3 measures `2304:1296:0:72` in a 2304 × 1440 frame. Choose a new cut at a layout change or screen share. The rectangle and camera count apply to the whole cut.

## Delivery profiles

`--platform universal` is the default. The same delivery MP4 serves all three destinations for a **3–180 second** clip up to **300 MB**, subject to the posting account's duration allowance. All profiles use square-pixel 9:16, progressive H.264 High Profile, 4:2:0, and 30 fps. An input soundtrack becomes 48 kHz AAC-LC at a nominal 128 kb/s in the MP4. Mono stays mono, and stereo stays stereo. The MP4 has its index at the front and omits edit lists. Video uses variable bitrate capped at 8 Mb/s, reduced if the selected duration needs a lower bitrate to meet the file limit.

| `--platform` | Duration and size enforced by the CLI | Platform guidance |
| --- | --- | --- |
| `instagram` | 3–900 s, 300 MB | The Reels publishing endpoint accepts MOV or MP4, H.264 or HEVC, 23–60 fps and up to 1920 horizontal pixels. It recommends 9:16 and specifies AAC and a 25 Mb/s video ceiling. [Meta Reel specifications](https://developers.facebook.com/documentation/instagram-platform/instagram-graph-api/reference/ig-user/media) |
| `youtube` | Up to 180 s, 256 GB general upload ceiling | Shorts accept square or vertical video. YouTube recommends H.264 in MP4, fast start, and preserving the recorded frame rate. The shared preset standardizes these recordings at 30 fps. [Shorts eligibility](https://support.google.com/youtube/answer/15424877?hl=en) · [Upload encoding](https://support.google.com/youtube/answer/1722171?hl=en) · [File size limit](https://support.google.com/youtube/answer/71673?hl=en) |
| `tiktok` | Up to 180 s by default, 4 GB | The Content Posting API recommends MP4/H.264, accepts 23–60 fps and 360–4096 pixels on each axis, and can receive up to 600 s. For a known creator allowance, pass `--tiktok-max-seconds N`. [Media transfer limits](https://developers.tiktok.com/docs/en/content-posting-api-media-transfer-guide) · [Creator duration allowance](https://developers.tiktok.com/docs/en/content-posting-api-reference-query-creator-info) |
| `universal` | 3–180 s, 300 MB | Reuse the same file on all three platforms. A lower `--tiktok-max-seconds` also limits this profile. |

For example, `--platform youtube --begin 05:00 --length 45` selects a 45-second Short. With a known 300-second TikTok allowance, `--platform tiktok --tiktok-max-seconds 300 --begin 05:00 --length 240` selects a four-minute clip.

## Prerequisites and tests

Each script runs independently with Python 3 and the local FFmpeg tools. Check the CLI you intend to use. The supercut check encodes and probes a small Matroska file. The short-form check inspects the decoders for the three recordings and supercut tiers, the output encoders, gallery filters, Matroska and MP4 muxers, and audio bitstream filter.

```sh
python3 scripts/izzi-supercut.py --prerequisite-check
python3 scripts/izzi-video-short-forms.py --prerequisite-check
```

Use the corresponding install command if a check fails. It requests the `ffmpeg` package through Homebrew, APT, DNF or Pacman, then checks the installed capabilities again. The configured package source must supply libx264. An already capable installation passes without a package transaction.

```sh
python3 scripts/izzi-supercut.py --prerequisite-install
python3 scripts/izzi-video-short-forms.py --prerequisite-install
```

The fixture test generates its own three- and four-camera recordings and exercises the direct cut, the supercut second pass, a silent input, two distinct audio tracks and both prerequisite flags. The Episode 3 canary compares all four rows with the source at three timestamps, checks dialogue alignment and verifies every original audio packet by SHA-256. It writes the source-audio master, delivery MP4 and a three-frame contact sheet under `outputs/short-forms/`. Test and canary

```sh
python3 tests/video-short-forms.py
python3 tests/video-short-forms.py --episode-3 \
  '/home/bkoz/alpha60-podcast/alpha60 Podcast, Episode 3： Asian American Media [uY6-FWzyN3w].webm'
```
