---
title: System Design Patterns You Should Master — Cheat Sheet
group: Case Studies
tone: project
level: Advanced
tagline: Every reusable HLD pattern from this track on one page — what problem it solves and when to reach for it.
source: Piyush Garg · System Design Patterns you should Master
---
## Scaling & performance
| Pattern | Solves | Reach for it when |
|---|---|---|
| Horizontal scaling + stateless services | one server's limits | traffic grows; keep state in DB/cache |
| Load balancing | uneven load, dead servers | > 1 server |
| Caching (cache-aside, write-through) | slow/expensive reads | read-heavy, hot data |
| CDN | far-away users, static/media load | images, video, JS/CSS |
| Read replicas | read load on DB | 10:1 read:write |
| Sharding + consistent hashing | data/writes exceed one node | TBs of data, write-heavy |
| Indexing | slow queries | frequent filters/sorts |
| Bloom filter | expensive "does it exist?" checks | lots of negative lookups |
| Async processing (queues) | slow work blocks users | emails, encoding, reports |

## Data consistency
| Pattern | Solves |
|---|---|
| Quorum (R + W > N) | tunable consistency in replicated stores |
| Optimistic / pessimistic locking | concurrent updates, double booking |
| 2PC | atomic commit across a few databases |
| Saga (choreography / orchestration) | consistency across microservices |
| Transactional outbox + CDC | dual writes (DB + broker) |
| Idempotency keys | duplicate requests and retries |
| Event sourcing | audit trail, rebuildable state |
| CQRS | different read/write shapes and scale |

## Resilience
| Pattern | Solves |
|---|---|
| Timeouts | waiting forever |
| Retry with backoff + jitter | transient failures (without retry storms) |
| Circuit breaker | hammering a failing dependency, cascading failure |
| Bulkhead | one dependency exhausting all resources |
| Rate limiting (token bucket) | abuse and overload |
| Active-passive / active-active | single points of failure, region outages |
| Single-flight + jittered TTL | thundering herd / cache stampede |
| Gossip + heartbeats | membership and failure detection without a leader |
| Dead letter queue | poison messages blocking consumers |

## Architecture & communication
| Pattern | Solves |
|---|---|
| API gateway / BFF | many services, many clients |
| Service discovery | dynamic instance addresses |
| Service mesh (sidecar) | cross-cutting network concerns in every service |
| Pub/sub (Kafka) | one event, many consumers |
| Strangler fig | migrating a monolith safely |
| WebSocket / SSE | real-time server → client updates |
| Pre-signed URLs | large uploads bypassing app servers |
| Adaptive bitrate + segments | video over unreliable networks |

## How to use this in an interview
1. Find the **bottleneck** your numbers point to (estimation).
2. Name the **pattern** that removes it.
3. State the **trade-off** it introduces (consistency, cost, complexity).
4. Explain how you'd **detect** when it's no longer enough.

## Interview questions
<details><summary>How do you use patterns in an HLD interview?</summary>

Identify the bottleneck from your estimates, name the pattern that removes it, then state the trade-off it introduces.

</details>
<details><summary>Which pattern solves duplicate requests?</summary>

Idempotency keys (plus at-least-once delivery with idempotent consumers).

</details>
<details><summary>Which pattern keeps one failing dependency from taking the system down?</summary>

Circuit breaker with timeouts, plus bulkheads to isolate resources.

</details>

## Takeaway
HLD interviews are pattern matching with justification: problem → pattern → trade-off → numbers.
