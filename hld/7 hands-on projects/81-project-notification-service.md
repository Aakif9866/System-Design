---
title: "Project: Notification Service with Outbox + Kafka"
group: Hands-on Projects
tone: project
level: Advanced
difficulty: Advanced
stack: TypeScript · Postgres · Redpanda · Redis
kind: project
tagline: Reliable multi-channel notifications: transactional outbox, user preferences, templates, retries and dedupe.
---
## What you'll build
Domain services write events through an outbox; a notification service consumes them, applies preferences and quiet hours, renders templates and delivers via email, SMS (mock) and push (web push), exactly once from the user's point of view.

## What you'll learn
[Dual write & outbox](/hld/20-dual-write-outbox/) · [Kafka](/hld/17-message-queues-kafka/) · [Idempotency](/hld/21-idempotent-apis/) · [Notification engine (LLD)](/lld/14-notification-engine/) · [Webhooks](/hld/52-webhooks/)

## Architecture
```text
 order-service: BEGIN; INSERT order; INSERT outbox(event); COMMIT
 outbox relay (polls every 200 ms) ─▶ Redpanda "events"
 notification-service consumer:
   dedupe (event_id in Redis SET NX, 7-day TTL) → load preferences → choose channels
   → render template (handlebars) → channel queues (email/sms/push) → senders with retries → delivery log
```

## Stack & libraries
| Concern | Library |
|---|---|
| Events | `kafkajs` + Redpanda |
| DB | `pg` / `drizzle-orm` |
| Templates | `handlebars` |
| Email | `nodemailer` + Mailpit |
| Web push | `web-push` |
| Queues per channel | `bullmq` |
| Alternative | Debezium CDC instead of a polling relay |

## Milestones
- [ ] Order service with an outbox table written in the same transaction
- [ ] Outbox relay publishing unsent rows in order and marking them sent
- [ ] Kill the relay mid-publish; prove events are published at least once and never lost
- [ ] Notification consumer with Redis-based dedupe on event id
- [ ] User preferences (channels per event type) and quiet hours
- [ ] Templates per event type and locale
- [ ] Per-channel queues with retries and a DLQ
- [ ] Delivery log table + simple admin page
- [ ] Batch digest: collapse 20 "new follower" events into one email

## Done when
No event is lost when any component crashes, users never receive duplicates, and preferences/quiet hours are respected.

## Stretch goals
Debezium CDC relay · provider failover (primary/secondary email provider with a circuit breaker) · per-user rate limits.
