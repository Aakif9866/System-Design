---
title: "Project: Background Job Queue with Retries & DLQ"
group: Hands-on Projects
tone: project
level: Intermediate
difficulty: Intermediate
stack: TypeScript · BullMQ · Redis
kind: project
tagline: Offload slow work to workers: retries with exponential backoff, scheduled jobs, concurrency limits and a dead-letter queue.
---
## What you'll build
An API that enqueues jobs (send email, generate PDF invoice, resize image) and a worker fleet that processes them with retries, priorities, rate limits and a dashboard.

## What you'll learn
[Message queues](/hld/17-message-queues-kafka/) · [Job scheduler design](/hld/66-distributed-job-scheduler/) · [Retry & circuit breaker](/hld/29-fault-tolerance-patterns/) · [Producer–consumer (LLD)](/lld/46-producer-consumer/)

## Architecture
```text
 API ─▶ BullMQ queue "emails" / "invoices" (Redis) ─▶ workers (concurrency 10 each, 3 replicas)
            delayed + repeatable (cron) jobs                │ fail → retry (exp. backoff, 5 attempts)
                                                            └─ give up → failed set (DLQ) → Bull Board UI → manual retry
```

## Stack & libraries
| Concern | Library |
|---|---|
| Queue | `bullmq` (Redis-backed) |
| Dashboard | `@bull-board/api` + `@bull-board/fastify` |
| Email (dev) | `nodemailer` + MailHog/Mailpit container |
| PDF | `pdfkit` |
| HTTP | `fastify` |
| Alternatives | Python `arq`/Celery · Go `asynq` · AWS SQS + Lambda |

## Milestones
- [ ] Compose Redis + Mailpit; API endpoint that enqueues `send-email` jobs
- [ ] Worker with concurrency 10; process jobs and log durations
- [ ] Make 30% of jobs fail randomly; configure 5 attempts with exponential backoff
- [ ] Failed jobs land in the failed set; expose them in Bull Board and retry manually
- [ ] Idempotency: job id = business key (e.g. `invoice:{orderId}`) so duplicates are ignored
- [ ] Delayed jobs ("send reminder in 24 h") and a repeatable nightly report (cron)
- [ ] Priorities: password-reset emails jump ahead of newsletters
- [ ] Rate-limit the email queue to the provider's limit (e.g. 50/s)
- [ ] Graceful shutdown: workers finish in-flight jobs on SIGTERM
- [ ] Scale to 3 worker replicas and measure throughput

## Done when
Failures retry and eventually land in the DLQ, duplicate enqueues don't double-send, and shutting down a worker loses nothing.

## Stretch goals
Swap Redis for SQS · job progress via WebSocket to the UI · a flow (parent job waits for child jobs).
