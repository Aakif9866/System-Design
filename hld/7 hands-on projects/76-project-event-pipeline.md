---
title: "Project: Order Event Pipeline with Redpanda"
group: Hands-on Projects
tone: project
level: Intermediate
difficulty: Intermediate
stack: TypeScript · kafkajs · Redpanda · Postgres
kind: project
tagline: Producers, partitions, consumer groups, retries and a dead-letter queue: see Kafka semantics with your own eyes.
---
## What you'll build
An order service publishing `OrderPlaced` events keyed by order id, and three consumer groups (email, inventory, analytics). Then deliberately kill consumers, add partitions and inject poison messages.

## What you'll learn
[Message queues & Kafka](/hld/17-message-queues-kafka/) · [Idempotent APIs](/hld/21-idempotent-apis/) · [Stream processing](/hld/51-stream-processing/)

## Architecture
```text
 order-api ─▶ topic "orders" (6 partitions, key = order_id)
                 ├─ group "email"      (2 consumers)
                 ├─ group "inventory"  (3 consumers) ─▶ Postgres (processed_events table for dedupe)
                 └─ group "analytics"  (1 consumer)  ─▶ per-minute counts
 failures ─▶ retry topic (with delay) ─▶ after 3 attempts ─▶ orders.DLQ
```

## Stack & libraries
| Concern | Library |
|---|---|
| Broker | Redpanda (Kafka-compatible, single binary) + Redpanda Console |
| Client | `kafkajs` |
| DB | `pg` |
| Validation | `zod` (event schemas) |
| Alternative | Go `franz-go` · Python `confluent-kafka` |

## Milestones
- [ ] Compose Redpanda + Console; create `orders` with 6 partitions
- [ ] Producer endpoint `POST /orders` publishing JSON events keyed by order id
- [ ] Email consumer group with 2 instances; watch partition assignment in the console
- [ ] Kill a consumer and observe the rebalance; restart and confirm no loss
- [ ] Inventory consumer with idempotency (`processed_events` primary key on event id)
- [ ] Commit offsets only after processing (at-least-once); prove it with a crash mid-batch
- [ ] Poison message → retry topic → DLQ after 3 attempts; a small CLI to replay the DLQ
- [ ] Analytics consumer: orders per minute, reset offsets to rebuild from scratch
- [ ] Measure consumer lag under a 5k msg/s burst

## Done when
You can explain (and demo) partition assignment, rebalancing, at-least-once delivery with dedupe, replay from offsets, and DLQ handling.

## Stretch goals
Schema registry with Avro/Protobuf · exactly-once transactional producer · a Kafka Streams/Flink job for windowed counts.
