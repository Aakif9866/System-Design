---
title: Design a Key-Value Store (DynamoDB)
group: Case Studies
tone: project
level: Advanced
tagline: Partitioning, replication, quorums, versioning, failure detection — Amazon Dynamo's design, piece by piece.
source: Shrayansh · Design a Key-Value Store (DynamoDB)
---
## Requirements
`put(key, value)`, `get(key)`; small values (< 1 MB); huge scale (PBs); **always writable** (shopping cart must never reject an add) → AP system; tunable consistency; automatic scaling; no single point of failure.

## Single node first
A hash map in memory + a **write-ahead log** for durability + an **LSM tree** on disk (memtable → immutable SSTables, compacted in background; Bloom filters skip SSTables on reads). Doesn't fit one machine → distribute.

## The distributed design — each problem, one technique
| Problem | Technique |
|---|---|
| Partition data across nodes | **Consistent hashing** with virtual nodes |
| Availability & durability | **Replicate** each key to the next **N** nodes clockwise (the *preference list*) |
| Tunable consistency | **Quorum**: write to W, read from R; **R + W > N** → strong; e.g. N=3, W=2, R=2 |
| Concurrent writes / conflicts | **Vector clocks** (versioning) + client or last-write-wins reconciliation |
| Temporary node failure | **Sloppy quorum + hinted handoff**: write to a healthy stand-in, which hands the data back later |
| Permanent failure / divergence | **Anti-entropy** with **Merkle trees** (compare hashes of key ranges, sync only differences) |
| Membership & failure detection | **Gossip protocol** |
| Read path repair | **Read repair**: if replicas disagree on read, update stale ones |

```text
 put(k): coordinator = first node for hash(k) on ring
         send to N=3 replicas, wait for W=2 acks → success
 get(k): ask N replicas, wait for R=2 → return latest version (or all conflicting versions)
```

```viz quorum
```

## Tuning examples
- **N=3, W=1, R=3** — fast writes.
- **N=3, W=3, R=1** — fast reads.
- **N=3, W=2, R=2** — balanced, strongly consistent reads.

## Vector clocks in one example
`D1 [Sx:1]` → updated by Sx → `D2 [Sx:2]` → concurrently updated by Sy and Sz → `D3 [Sx:2,Sy:1]` and `D4 [Sx:2,Sz:1]`. Neither descends from the other → **conflict**, returned to the client to merge (e.g. union of cart items) → `D5 [Sx:3,Sy:1,Sz:1]`.

## Interview questions
<details><summary>How does a Dynamo-style store stay writable during failures?</summary>

Sloppy quorums with hinted handoff: writes go to healthy stand-ins and are handed back later.

</details>
<details><summary>What do vector clocks detect?</summary>

Concurrent (conflicting) versions that don't descend from each other, so the client can reconcile them.

</details>
<details><summary>How does anti-entropy work?</summary>

Replicas compare Merkle tree hashes of key ranges and sync only the ranges that differ.

</details>

## Takeaway
A Dynamo-style store is a combination of techniques from this track: consistent hashing, replication, quorums, vector clocks, hinted handoff, Merkle trees and gossip.
