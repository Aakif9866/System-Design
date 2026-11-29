---
title: Design an Image Generation Service
group: Case Studies
tone: project
level: Advanced
tagline: Long-running GPU jobs: queues, priority tiers, progress updates, safety filters and storage/CDN delivery.
kind: case-study
---
## Requirements
Users submit prompts; get 1–4 images in ~10–30 s; free and paid tiers with different priority; NSFW/abuse prevention; history of generations; millions of images per day.

## Why it's a queue problem
Each job occupies a GPU for seconds. You can't hold HTTP requests open for unbounded queue times, so it's **async**: submit → job id → progress → result.

## Architecture
```text
 client ─▶ API: validate, quota check, prompt safety check ─▶ job queue (priority: paid > free)
                └─ returns job_id; client listens via SSE/WebSocket (or polls)
 GPU workers (autoscaled on queue depth): pull job → generate (diffusion steps, batch similar sizes) → output safety check
           → upload to object storage → job DONE (urls) → push update
 CDN serves images; metadata DB stores prompt, params, user, urls; abuse logs
```

## Deep dives
- **Fairness and priority**: separate queues or weighted scheduling; per-user concurrency limits so one user can't occupy the fleet.
- **GPU efficiency**: batch jobs with the same resolution/model, keep models resident in memory, use optimised runtimes, spot GPUs for free tier.
- **Autoscaling** on queue depth and wait time; slow GPU cold starts → keep warm capacity at peak hours.
- **Safety** both before (prompt classifiers, blocked terms) and after (image classifiers); watermarking/provenance metadata (C2PA).
- **Progress UX**: queue position and step progress via SSE; previews of intermediate steps.
- **Cost**: free-tier quotas, lower resolution/steps for free users, caching identical prompt+seed requests.

## Interview questions
<details><summary>Why make generation asynchronous?</summary>

GPU time per job is long and queue waits vary; returning a job id and pushing progress avoids long-held connections and timeouts.

</details>
<details><summary>How do you give paid users faster results?</summary>

Priority queues or weighted scheduling, reserved GPU capacity for paid tiers, and per-user concurrency limits for free users.

</details>
<details><summary>Where do safety checks go?</summary>

On the prompt before queueing and on the generated image before delivery, plus abuse monitoring and rate limits.

</details>

## Takeaway
Async job queue with priorities, autoscaled GPU workers, safety checks on both ends, object storage + CDN delivery, and live progress updates.
