---
title: Design a CI/CD Platform (GitHub Actions-style)
group: Case Studies
tone: project
level: Advanced
tagline: Run millions of untrusted build jobs: event intake, scheduling, isolated runners, caching, logs and secrets.
kind: case-study
---
## Requirements
Trigger workflows on git events; run jobs defined in YAML on Linux/macOS/Windows runners; stream logs live; cache dependencies; store artifacts; inject secrets safely; millions of jobs/day; jobs run **untrusted code**.

## Architecture
```text
 git push/PR webhook → event intake (dedupe, verify signature) → Kafka
   → workflow engine: parse YAML → build job DAG (needs:, matrix) → enqueue ready jobs (priority by plan)
   → scheduler: match job labels (os, size, gpu) to runner pools; per-org concurrency limits
   → runners: ephemeral VM/microVM per job (Firecracker), pull image, mount cache, inject short-lived secrets/OIDC token
        stream logs → log service (append per job step, WebSocket to UI; archive to object storage)
        upload artifacts/cache → object storage (content-addressed, keyed by lockfile hash)
   → job status → workflow engine advances the DAG → status checks back to the git host
```

## Deep dives
- **Isolation**: each job gets a fresh microVM, destroyed after; no state leaks between customers. Network egress controls; secrets withheld from fork PRs.
- **Autoscaling runner pools** on queue depth per label; warm pools for fast start; spot capacity for cheaper tiers.
- **Caching**: content-addressed caches keyed by lockfile hashes; dependency proxies cut external downloads.
- **Fairness**: per-org concurrency quotas and priority queues so one org's 10,000-job matrix doesn't starve others.
- **Reliability**: idempotent job state transitions, leases with heartbeats so jobs on dead runners are retried, at-least-once events with dedupe.

## Interview questions
<details><summary>How do you safely run untrusted code from millions of users?</summary>

Ephemeral microVMs per job, destroyed afterwards, with network restrictions, no shared state, and secrets only for trusted triggers.

</details>
<details><summary>How are live logs delivered?</summary>

Runners stream log chunks to a log service that appends per step and fans out to viewers via WebSocket/SSE, then archives to object storage.

</details>
<details><summary>How do you prevent one organisation from hogging runners?</summary>

Per-org concurrency limits and weighted/priority scheduling across tenants.

</details>

## Takeaway
Event intake → DAG engine → label-aware scheduler → ephemeral isolated runners, with streaming logs, content-addressed caches and strict tenant fairness.
