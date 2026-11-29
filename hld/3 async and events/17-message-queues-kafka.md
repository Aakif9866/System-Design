---
title: Message Queues & Distributed Messaging (Kafka, RabbitMQ)
group: Async & Events
tone: structural
level: Intermediate
tagline: Decouple services, absorb traffic spikes and process work asynchronously — point-to-point vs pub/sub, and how Kafka scales.
source: Piyush Garg · Master Queues + Shrayansh · Distributed Messaging Queue
---
## Why queues
- **Decoupling** — the producer doesn't know or wait for consumers.
- **Async processing** — respond to the user now, send the email/encode the video later.
- **Load levelling** — a spike of 50k orders/min is buffered; workers drain at their own pace.
- **Reliability** — if a consumer is down, messages wait instead of being lost.

```text
 Order service ──produce──▶ [ queue ] ──consume──▶ Email worker, Invoice worker, Analytics
```

## Two messaging models
| Point-to-point (queue) | Publish/subscribe (topic) |
|---|---|
| each message consumed by **one** consumer | each message delivered to **every** subscriber group |
| work distribution: video encoding jobs | event broadcast: "OrderPlaced" → email, inventory, analytics |
| RabbitMQ queue, AWS SQS | Kafka topic, SNS, Google Pub/Sub |

## Kafka architecture (the one to know)
```text
 Topic "orders" = Partition 0 [m0 m1 m2 m3 ...]   ← append-only log, ordered within a partition
                  Partition 1 [m0 m1 ...]
                  Partition 2 [m0 m1 m2 ...]
 Producer: partition = hash(key) % P     (same key → same partition → ordered per key)
 Consumer group A: C1←P0, C2←P1, C3←P2   (each partition read by one consumer in a group)
 Consumer group B: its own offsets, reads everything independently
 Brokers store partitions; each partition has a leader + replicas (replication factor 3)
```
- Messages are **retained** (days) — consumers track their own **offset**, can replay.
- **Parallelism = number of partitions.** More consumers than partitions = idle consumers.
- Ordering is guaranteed **only within a partition** → choose the key carefully (`order_id`, `user_id`).

```viz kafka
```

## Kafka vs RabbitMQ
| Kafka | RabbitMQ |
|---|---|
| distributed commit log, huge throughput, replay | smart broker with routing (exchanges), per-message ack |
| event streaming, logs, analytics, event sourcing | task queues, complex routing, RPC-style work |

## Delivery guarantees
- **At most once** — commit offset before processing; may lose messages.
- **At least once** (default) — process then commit; may get duplicates → **make consumers idempotent**.
- **Exactly once** — Kafka transactions + idempotent producers, within Kafka; end-to-end still needs idempotent sinks.

## Handling failures
Retries with backoff → after N failures send to a **Dead Letter Queue (DLQ)** for inspection. Monitor **consumer lag**.

## Interview questions
<details><summary>How does Kafka guarantee ordering?</summary>

Only within a partition; messages with the same key go to the same partition.

</details>
<details><summary>What limits consumer parallelism in Kafka?</summary>

The number of partitions: each partition is consumed by at most one consumer per group.

</details>
<details><summary>What is a dead letter queue?</summary>

A queue for messages that keep failing after retries, so they don't block others and can be inspected.

</details>

## Takeaway
Queues turn synchronous chains into resilient async pipelines. For Kafka remember: partitions = parallelism + ordering, consumer groups, offsets, at-least-once + idempotency.
