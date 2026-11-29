---
title: High Availability & Resilience — Active-Passive vs Active-Active
group: Microservices & Resilience
tone: behavioral
level: Advanced
tagline: Eliminate single points of failure with redundancy, failover and multi-region designs.
source: Shrayansh · Design High Availability & Resilience System
---
## Availability in nines
| Availability | Downtime per year | per month |
|---|---|---|
| 99% | 3.65 days | 7.3 h |
| 99.9% | 8.76 h | 43.8 min |
| 99.99% | 52.6 min | 4.4 min |
| 99.999% | 5.26 min | 26 s |

Components in **series** multiply: two 99.9% services in a chain = 99.8%. In **parallel** (redundant): 1 − (0.001 × 0.001) = 99.9999%. Redundancy is how you buy nines.

## Active–Passive (failover)
```text
 traffic ──▶ [Active]  ──replicates──▶ [Passive / standby]
             heartbeat ◀──────────────▶   takes over if heartbeats stop
```
- **Hot standby** — running and synced, failover in seconds. **Warm** — running, partly synced. **Cold** — started on failure (minutes–hours).
- ✅ Simple, no write conflicts.
- ❌ Standby capacity sits idle; failover takes time; risk of **split brain** (both think they're active) → use a quorum/witness or fencing.

## Active–Active
```text
            ┌──▶ [Node / Region A] ◀──sync──▶ [Node / Region B] ◀──┐
 traffic ───┤                                                       │ both serve traffic
            └───────────── load balancer / GeoDNS ──────────────────┘
```
- ✅ All capacity used, instant failover (just stop routing to the dead one), lower latency with multi-region.
- ❌ Data sync between actives: conflicts for concurrent writes (last-write-wins, CRDTs, or partition users by region so each record has one home); harder to build.

## Building blocks of HA
- No single point of failure: redundant LBs, app servers, DB replicas, multiple availability zones.
- **Health checks + automatic failover.**
- **Replication** of data (sync for zero data loss, async for performance).
- **Graceful degradation** — serve cached/partial content when a dependency fails.
- Fault tolerance patterns (timeouts, circuit breakers, bulkheads).
- **Disaster recovery targets:** **RPO** (how much data can you lose — minutes of writes?) and **RTO** (how long can you be down?).
- Practice failure: chaos engineering (Netflix Chaos Monkey), game days.

## Interview questions
<details><summary>Active-passive vs active-active?</summary>

Active-passive keeps a standby that takes over on failure; active-active serves traffic from all nodes, using capacity fully but requiring data conflict handling.

</details>
<details><summary>What are RPO and RTO?</summary>

RPO: how much data loss is acceptable. RTO: how long recovery may take.

</details>
<details><summary>How do redundant components affect availability?</summary>

In parallel they multiply failure probabilities (1 − 0.001² = 99.9999%); in series they multiply availabilities (lower).

</details>

## Takeaway
Active-passive is simpler, active-active uses all capacity and fails over instantly but must solve data conflicts. Choose by RPO/RTO and budget.
