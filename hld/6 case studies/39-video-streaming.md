---
title: How Video Streaming Works at Scale (YouTube / Netflix)
group: Case Studies
tone: project
level: Advanced
tagline: Upload, transcode into many resolutions, chunk, distribute via CDN, and adapt quality to the viewer's network.
source: Piyush Garg · How Video Streaming Works on Scale
---
## Requirements
Upload videos; watch with minimal buffering on any device/network; scale to millions of concurrent viewers; recommendations/search out of scope.

## Upload & processing pipeline
```text
 Creator ─▶ Upload service ─(pre-signed URL)─▶ Object storage: raw/ (S3)
                                                     │ event
                                                     ▼
                                               Queue (SQS/Kafka)
                                                     ▼
                                    Transcoding workers (FFmpeg, autoscaled, parallel per chunk)
                     ┌─────────────┬──────────────┼──────────────┬─────────────┐
                   240p          480p           720p          1080p          4K      (+ codecs H.264 / VP9 / AV1)
                     └──── split into 2–10 s segments + manifest (HLS .m3u8 / DASH .mpd) ────┘
                                                     ▼
                                     Object storage: processed/  ──▶  CDN edge caches worldwide
                                     Metadata DB: video id, title, status, manifest URL
```
- **Pre-signed URLs** — clients upload directly to S3, not through your servers.
- **Resumable/chunked uploads** for big files.
- **Parallel transcoding** — split the video into chunks, transcode chunks on many workers, stitch the results. A DAG of tasks: inspect → transcode → thumbnails → captions → DRM.

## Playback — Adaptive Bitrate Streaming (ABR)
```text
 Player: GET manifest.m3u8 → lists each quality's segment playlist
         download seg1 @720p ... measure bandwidth/buffer
         network drops → seg5 @360p   network recovers → seg9 @1080p
```
**HLS** (Apple) and **MPEG-DASH** are the standard protocols. Segments are plain HTTP files → perfectly cacheable by CDNs.

## Why CDNs are everything
A popular video served from one origin would melt it. CDN edges near users serve cached segments; **Netflix Open Connect** even places cache boxes inside ISPs. Popular content is pre-pushed; the long tail is pulled on demand.

## Other details
- **Live streaming:** RTMP/SRT ingest → real-time transcoding → low-latency HLS/DASH (or WebRTC for sub-second).
- **View counts:** aggregate asynchronously (Kafka + stream processing), not a DB write per view.
- **Storage cost:** many renditions × many videos → tier cold videos to cheaper storage.

## Interview questions
<details><summary>What is adaptive bitrate streaming?</summary>

Video is split into short segments at several qualities; the player picks each segment's quality based on measured bandwidth (HLS/DASH).

</details>
<details><summary>Why upload through pre-signed URLs?</summary>

Clients upload large files directly to object storage, bypassing and protecting the app servers.

</details>
<details><summary>Why is a CDN essential for video?</summary>

Segments are cacheable HTTP files; serving them from edges near users avoids melting the origin and cuts latency.

</details>

## Takeaway
Upload directly to object storage, transcode in parallel into segmented multi-bitrate renditions, distribute via CDN, and let the player adapt quality per segment.
