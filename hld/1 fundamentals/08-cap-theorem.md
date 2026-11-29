---
title: CAP Theorem (and PACELC)
group: Fundamentals
tone: concept
level: Intermediate
tagline: When the network splits, choose consistency or availability — and even when it doesn't, choose latency or consistency.
source: Shrayansh · CAP Theorem
---
## The three properties
- **C — Consistency:** every read gets the most recent write (all nodes show the same data).
- **A — Availability:** every request gets a (non-error) response, even if some nodes are down.
- **P — Partition tolerance:** the system keeps working even if the network between nodes breaks.

## The theorem
**In a distributed system, when a network partition happens, you can have only one of C or A.**

Partitions *will* happen (cables, switches, cloud zones fail), so P is mandatory. The real choice is **CP vs AP during a partition**.

```text
   Node 1 (India)  ✕ network broken ✕  Node 2 (US)
   user writes balance = 500 to Node 1
   another user reads from Node 2 ... what should Node 2 do?
     CP: refuse / error until it can sync     → correct but unavailable
     AP: answer with old value (1000)         → available but stale
```

| Choose | Behaviour in partition | Good for | Examples |
|---|---|---|---|
| **CP** | reject requests that can't be made consistent | banking, inventory, bookings, leader election | HBase, MongoDB (default), ZooKeeper, etcd |
| **AP** | always answer, sync later (**eventual consistency**) | social feeds, likes, carts, DNS | Cassandra, DynamoDB, CouchDB |
| CA | only possible without partitions = single node | a single Postgres server | |

## Consistency is a spectrum
**Strong** (linearizable) → **read-your-writes** → **monotonic reads** → **eventual**. Many systems let you tune it per request: Cassandra/Dynamo **quorum**: with N replicas, write to W, read from R; if **R + W > N** you read the latest write.

```viz quorum
```

## PACELC — the fuller picture
**If Partition → choose A or C; Else (normal operation) → choose Latency or Consistency.**
Even without failures, waiting for all replicas to confirm (consistency) costs latency.
- DynamoDB/Cassandra: **PA/EL** (available + fast, eventually consistent).
- Traditional RDBMS clusters, Spanner: **PC/EC**.

## Interview questions
<details><summary>Can a distributed system be CA?</summary>

Not in practice: partitions happen, so during one you must pick consistency or availability. CA only describes a single node.

</details>
<details><summary>Give a CP and an AP use case.</summary>

CP: bank balances, seat booking, leader election. AP: social likes, shopping carts, DNS.

</details>
<details><summary>What does PACELC add?</summary>

Even without partitions there's a trade-off between latency and consistency (waiting for replicas).

</details>

## Takeaway
Don't say "my system is CA". Say which data needs strong consistency (payments) and which can be eventual (likes), and pick per component.
