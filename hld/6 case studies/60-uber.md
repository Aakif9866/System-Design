---
title: Design Uber (Ride Hailing)
group: Case Studies
tone: project
level: Advanced
tagline: Real-time driver locations, nearby matching, trip state, surge pricing and ETAs at city scale.
kind: case-study
---
## Requirements
Riders request rides and see nearby cars; drivers stream location every ~4 s; match the best nearby driver; live trip tracking; fare with surge; payments after the trip.
**Scale:** 5 M concurrent drivers → ~1.25 M location updates/s. Matching < 1 s. Trip state must never be lost.

## High-level design
```text
 Driver app ── location every 4s ──▶ Location service ─▶ in-memory geo index (cells → drivers), sharded by city/cell
                                           └─ Kafka: location stream ─▶ ETA/surge/analytics
 Rider app ── request ride ──▶ Trip service ─▶ Matching service: candidates from geo index (cell + neighbours)
                                    │                rank by ETA (routing engine), rating, acceptance
                                    │          ─▶ offer to driver (push/WebSocket), 10 s to accept, else next
                                    └─▶ Trips DB (state machine: REQUESTED → ACCEPTED → ARRIVED → IN_TRIP → COMPLETED)
 Pricing service: base + distance/time × surge(cell demand / supply)     Payment service: charge after trip (idempotent)
```

## Deep dives
- **Locations are ephemeral**: keep latest position in memory/Redis (`GEOADD`/H3 cells); only trip breadcrumbs are persisted. Don't write 1 M updates/s into a relational DB.
- **Matching**: query the rider's cell and neighbours, compute road ETA for top candidates (not straight-line distance), atomically claim the driver so two trips can't grab them.
- **Surge**: per cell, compare open requests vs available drivers over a sliding window (stream processing), smooth changes to avoid flapping.
- **Reliability**: the trip service is the source of truth; WebSocket disconnects must not lose state, so clients resync trip state on reconnect.
- **Geo-sharding**: cities are naturally independent → shard by region; cross-region trips are rare.

## Interview questions
<details><summary>Why not store every location update in the database?</summary>

1 M+ writes/s of data that's stale in seconds; keep it in memory, persist only what trips need.

</details>
<details><summary>How do you avoid assigning one driver to two riders?</summary>

Claim the driver atomically (compare-and-set on driver status in Redis or a lock) before sending the offer; release on decline/timeout.

</details>
<details><summary>How is surge computed?</summary>

Demand/supply ratio per geo cell over a short window from streaming data, mapped to a smoothed multiplier.

</details>

## Takeaway
Ephemeral locations in a sharded in-memory geo index, ETA-based matching with atomic driver claims, a durable trip state machine, streaming surge.
