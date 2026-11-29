---
title: Design a Distributed Job Scheduler
group: Case Studies
tone: project
level: Advanced
tagline: Run millions of cron and delayed jobs exactly when due, at least once, without double execution.
kind: case-study
---
## Requirements
Users schedule jobs (one-off at a time, or cron), with retries, timeouts and history. Millions of jobs; fire within seconds of the due time; survive node failures; a job should not run twice concurrently.

## Architecture
```text
 API ─▶ Jobs DB (job definitions, next_run_at, status)  ── index on next_run_at
           │
 Scheduler (leader-elected or partitioned): every second
   SELECT ... WHERE next_run_at <= now() AND status='SCHEDULED' LIMIT 1000 FOR UPDATE SKIP LOCKED
   → mark QUEUED, compute next run for cron → push to queue (Kafka/SQS)
           │
 Worker pool ─▶ claim job (lease with heartbeat) ─▶ execute (with timeout) ─▶ record result
   failure → retry with backoff (attempts++) → after max attempts → DLQ + alert
```

## Correctness details
- **Claiming**: `FOR UPDATE SKIP LOCKED` lets many schedulers pick due jobs without picking the same row.
- **At-least-once**: a worker may die after doing the work but before acking → the job reruns. Jobs must be **idempotent** (or use a run id/fencing token).
- **Leases**: a running job has a lease renewed by heartbeats; an expired lease means the worker died and the job is requeued.
- **Time precision**: for huge numbers of near-future timers, use a **timing wheel** or time-bucketed tables (jobs grouped by minute) instead of scanning one big table.
- **Partitioning**: shard jobs by id hash; each scheduler instance owns some partitions.

## Interview questions
<details><summary>How do you prevent two schedulers picking the same job?</summary>

Row locks with SKIP LOCKED, partition ownership, or a single elected leader per partition.

</details>
<details><summary>Can you guarantee exactly-once execution?</summary>

Not in general; guarantee at-least-once delivery and make jobs idempotent so a rerun is harmless.

</details>
<details><summary>How do you detect a crashed worker?</summary>

Leases with heartbeats; when a lease expires without completion, the job is requeued.

</details>

## Takeaway
Due-time index + SKIP LOCKED claiming + queue + leased workers + retries/DLQ, with idempotent jobs.
