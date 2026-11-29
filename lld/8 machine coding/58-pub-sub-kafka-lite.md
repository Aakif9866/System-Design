---
title: Pub-Sub System (Kafka-lite)
group: Machine Coding
tone: project
level: Advanced
tagline: Topics, partitions, consumer groups and offsets: an in-memory message broker you can explain end to end.
---
## Requirements
- Create topics with N partitions; producers publish `(key, value)`; same key → same partition (ordering per key).
- Consumers subscribe as part of a **consumer group**; each partition is read by one consumer in the group; different groups read independently.
- Each group tracks its own **offset** per partition (replay possible).

## Design
```text
 Broker ◆──▶ * Topic(name) ◆──▶ * Partition(vector<Message> log)
   publish(topic, key, value)   → partition = hash(key) % N
   subscribe(topic, group, consumer) → rebalance: partitions spread round-robin over the group's consumers
   poll(topic, group, consumer) → messages from offset[group][partition] onward, then commit
 ConsumerGroup(name, consumers, map<partition, offset>)
```
It's the Observer idea made durable: messages are stored, and consumers pull at their own pace.

## Interview questions
<details><summary>Why can't two consumers in one group read the same partition?</summary>

It would break per-partition ordering and require coordination per message. One owner per partition keeps it simple; parallelism = number of partitions.

</details>
<details><summary>What does rebalancing mean?</summary>

When consumers join or leave, partitions are reassigned across the group's current consumers.

</details>
<details><summary>At-least-once vs at-most-once here?</summary>

Commit after processing → at-least-once (may reprocess after a crash). Commit before → at-most-once (may lose).

</details>

## Takeaway
Append-only partition logs, key hashing for order, groups owning partitions, and per-group offsets.
