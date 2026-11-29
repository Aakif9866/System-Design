---
title: Replication & Sharding (Partitioning)
group: Data & Storage
tone: creational
level: Intermediate
tagline: Copy data for availability and read scale; split data for write scale and size.
source: Piyush Garg · Crash Course Part 2 + Shrayansh · Scale to Million
---
## Replication — same data on many nodes
### Primary–replica (leader–follower)
```text
 writes ─▶ Primary ──(async/sync log shipping)──▶ Replica A, Replica B ◀── reads
```
- **Sync replication:** primary waits for replica ack → no data loss, slower writes.
- **Async replication:** fast writes, but **replication lag** and possible loss on primary crash.
- **Failover:** promote a replica when the primary dies (needs leader election to avoid two primaries = **split brain**).

### Multi-leader & leaderless
- **Multi-leader:** writes accepted in several regions → must resolve **conflicts** (last-write-wins, version vectors, CRDTs).
- **Leaderless (Dynamo/Cassandra):** write to W of N replicas, read from R; **R + W > N** gives overlap → latest value. Repair with read-repair and anti-entropy (Merkle trees).

### Read-after-write problems
User updates profile, refreshes, sees old data (read hit a lagging replica). Fixes: read your own writes from the primary for a few seconds, or track the replication position.

## Sharding — different data on different nodes
When one machine can't hold the data or handle the writes, split rows across **shards** by a **shard key**.

| Strategy | How | Pros | Cons |
|---|---|---|---|
| **Range** | `user_id 1–1M → S1, 1M–2M → S2` | range queries easy | hot spots (new users all on last shard) |
| **Hash** | `hash(user_id) % N` | even spread | resharding moves almost everything; no range queries |
| **Consistent hashing** | ring of hash space | adding a node moves ~1/N of keys | slightly more complex |
| **Directory / lookup** | a service maps key → shard | fully flexible | lookup service is a dependency |
| **Geo** | by region | data locality, compliance | uneven regions |

## Choosing a shard key
High cardinality, even distribution, and **matches the main query** (shard chats by `chat_id` so a chat's messages live together). A bad key → **hot shard** (celebrity problem).

## The pain of sharding
Cross-shard joins, cross-shard transactions (need 2PC/Saga), global unique IDs (Snowflake IDs), rebalancing. Delay sharding until needed — replicas + cache go a long way.

## Interview questions
<details><summary>Sync vs async replication?</summary>

Sync waits for replicas before acknowledging (no data loss, slower); async acknowledges immediately (fast, risk of losing recent writes and replication lag).

</details>
<details><summary>What makes a good shard key?</summary>

High cardinality, even distribution, and alignment with the main query so most requests hit one shard.

</details>
<details><summary>What is a hot shard and how do you fix it?</summary>

One shard gets disproportionate traffic (celebrity user). Fix by splitting the key (salting), caching, or dedicated handling for hot keys.

</details>

## Takeaway
Replication = copies (availability + reads). Sharding = pieces (writes + size). Big systems use both: each shard is itself replicated.
