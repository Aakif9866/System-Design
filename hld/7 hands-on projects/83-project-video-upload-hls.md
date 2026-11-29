---
title: "Project: Video Upload & HLS Streaming"
group: Hands-on Projects
tone: project
level: Advanced
difficulty: Advanced
stack: Next.js · MinIO (S3) · FFmpeg · BullMQ
kind: project
tagline: Direct-to-S3 uploads, a transcoding pipeline into adaptive-bitrate HLS, and a player that switches quality.
---
## What you'll build
Upload a video from the browser straight to object storage, transcode it into 360p/720p/1080p HLS renditions in a worker, and play it with adaptive bitrate.

## What you'll learn
[Video streaming at scale](/hld/39-video-streaming/) · [Object storage](/hld/46-object-storage/) · [CDN](/hld/43-cdn-deep-dive/) · [Job queues](/hld/79-project-job-queue/)

## Architecture
```text
 browser ─ pre-signed multipart PUT ─▶ MinIO "raw/"
    └─ POST /videos/{id}/complete ─▶ enqueue transcode(id)
 worker: download → ffmpeg → 3 renditions × 6 s segments + master.m3u8 → upload "hls/{id}/..." → status READY
 player (hls.js) ─▶ GET master.m3u8 (through Nginx cache as a mini-CDN) ─▶ switches rendition by bandwidth
```

## Stack & libraries
| Concern | Library |
|---|---|
| Object storage | MinIO + `@aws-sdk/client-s3`, `@aws-sdk/s3-request-presigner` |
| Uploads | `@uppy/core` + `@uppy/aws-s3` (multipart, resumable) |
| Transcoding | `ffmpeg` CLI (spawned from the worker) |
| Jobs | `bullmq` |
| Player | `hls.js` |
| Alternative | Python worker with `ffmpeg-python` |

## Milestones
- [ ] Compose MinIO, Redis, Nginx; create buckets
- [ ] Pre-signed multipart upload from the browser with progress and resume
- [ ] Video metadata table with statuses (UPLOADING → PROCESSING → READY / FAILED)
- [ ] Transcode job producing 3 HLS renditions and a master playlist
- [ ] Generate a thumbnail and duration with ffprobe
- [ ] hls.js player; throttle the network in DevTools and watch quality switch
- [ ] Nginx caching in front of MinIO for segments (`Cache-Control` long for segments, short for playlists)
- [ ] Retry failed transcodes; clean up partial outputs
- [ ] Parallelise: split long videos into chunks transcoded by several workers (or note why you didn't)

## Done when
A 500 MB upload survives a network drop, playback starts within ~2 s, and quality adapts to bandwidth.

## Stretch goals
DASH output · signed playback URLs · view counting via Kafka · captions (WebVTT).
