---
title: Design a Multi-Region Active-Active Platform
group: Case Studies
tone: project
level: Advanced
tagline: Serve users from several regions at once and survive a full region loss: routing, data replication and conflict strategy.
kind: case-study
---
## Requirements
Users worldwide get low latency from the nearest region; losing an entire region causes minutes of degradation at most and no data loss for critical data; deploys never hit all regions at once.

## Architecture
```text
 GeoDNS / anycast global load balancer (health-checked) → nearest healthy region
 each region: full stack (gateway, services, caches, queues) — stateless tiers identical everywhere
 data layer per class of data:
   user-homed data: each user's records have a home region (writes go there), replicated async to others for reads/failover
   global strongly-consistent data (payments, inventory): a globally consistent database (Spanner/CockroachDB) or single-writer region with fast failover
   caches: regional, never treated as truth
   events: regional Kafka with cross-region mirroring
```

## Data strategies (the hard part)
| Strategy | Trade-off |
|---|---|
| Home region per user/tenant | simple conflicts (one writer per record), cross-region users pay latency |
| Multi-leader with conflict resolution (LWW, CRDTs) | writes anywhere, conflicts possible |
| Globally consistent DB (consensus across regions) | strong consistency, higher write latency (cross-region round trips) |

## Operations
- Wave deployments: one region first, bake, then others.
- Regular failover drills (shift 100% of a region's traffic away) so failover is routine.
- Capacity: each region sized to absorb a failed region's share (N+1).
- Observe per region; alert on cross-region replication lag.

## Interview questions
<details><summary>What's the hardest part of active-active?</summary>

Data: concurrent writes in different regions create conflicts; you must choose home regions, conflict resolution or a globally consistent store per data type.

</details>
<details><summary>How much capacity does each region need?</summary>

Enough to take over the traffic of a failed region (N+1 planning), otherwise failover becomes a second outage.

</details>
<details><summary>How do you know failover works?</summary>

Practise it regularly by draining a region in production during low-risk windows and measuring impact.

</details>

## Takeaway
Stateless tiers everywhere, a deliberate data strategy per data class, health-checked global routing, N+1 capacity, wave deploys and routine failover drills.
