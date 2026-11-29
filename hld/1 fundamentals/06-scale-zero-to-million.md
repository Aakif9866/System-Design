---
title: Scale from Zero to Million Users
group: Fundamentals
tone: concept
level: Intermediate
tagline: The step-by-step evolution from one server to a global, multi-data-centre architecture.
source: Shrayansh · Scale from Zero to Million + Piyush Garg · Crash Course Part 2
---
## Stage 1 — single server (0 – 1k users)
Web app + database + files on one machine. DNS points to it. Simple, cheap, and one crash takes everything down.

## Stage 2 — separate the database (1k – 10k)
App server and DB on different machines → scale each independently. Choose SQL vs NoSQL here.

## Stage 3 — load balancer + multiple app servers (10k – 100k)
```text
 Users ─▶ LB ─▶ App1, App2, App3 ─▶ DB
```
App servers must be **stateless**: move sessions to Redis/DB or use JWT. Now any server can die.

## Stage 4 — database replication
```text
 writes ─▶ Primary ──replicates──▶ Replica 1, Replica 2 ◀─ reads
```
Most apps are read-heavy (≈ 90% reads). Replicas serve reads, the primary handles writes. If the primary dies, promote a replica. Trade-off: **replication lag** (a read right after a write may be stale).

## Stage 5 — cache + CDN
- **Cache** (Redis/Memcached) in front of the DB for hot data → DB load drops, latency goes from ~10 ms to < 1 ms.
- **CDN** serves images/JS/CSS/videos from edge locations near users.

## Stage 6 — multiple data centres
**GeoDNS** routes users to the nearest DC. Data is replicated across DCs. Plan for a full-DC failure.

## Stage 7 — message queues
Slow work (emails, thumbnails, notifications) moves to a queue + workers. The web tier responds instantly; workers scale independently and spikes are absorbed.

## Stage 8 — logging, metrics, automation
Centralised logs, metrics + alerting (Prometheus/Grafana), CI/CD, auto-scaling groups. You can't scale what you can't see.

## Stage 9 — shard the database (millions+)
One primary can't take all writes or store all data → **shard** (split rows across many DBs by a key such as `user_id`). Use **consistent hashing** to place shards. Accept harder joins and cross-shard transactions; denormalise where needed.

## Stage 10 — split into services
Teams and features grow → decompose into microservices with an API gateway (see Microservices module).

## Summary checklist
Stateless web tier · LB everywhere · replicate DB · cache aggressively · CDN for static · queues for async · multi-DC · shard data · monitor everything.

## Interview questions
<details><summary>What is usually the first bottleneck as you grow?</summary>

The single database: add read replicas and a cache before considering sharding.

</details>
<details><summary>Why move sessions out of app servers?</summary>

So the web tier is stateless and can scale horizontally and survive server failures.

</details>
<details><summary>When do you shard?</summary>

When one primary can't handle the write load or store the data even after vertical scaling, replicas and caching.

</details>

## Takeaway
Scaling is incremental: fix the **current** bottleneck, measure, repeat. Don't start with stage 10.
