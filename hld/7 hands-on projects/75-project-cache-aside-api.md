---
title: "Project: Cache-Aside API with Stampede Protection"
group: Hands-on Projects
tone: project
level: Beginner
difficulty: Beginner
stack: TypeScript · Fastify · Postgres · Redis
kind: project
tagline: Put Redis in front of a slow product API, measure the speedup, then break it with a stampede and fix it.
---
## What you'll build
A product catalogue API over Postgres with an artificial 200 ms query delay. Add cache-aside, invalidation on writes, then reproduce and fix a cache stampede.

## What you'll learn
[Caching strategies](/hld/13-caching-strategies/) · [Thundering herd](/hld/31-thundering-herd/) · [Observability](/hld/57-observability/)

## Architecture
```text
 k6 ─▶ Fastify ─▶ cache-aside: Redis GET product:{id} → miss → Postgres (slow) → SET with jittered TTL
          writes: UPDATE Postgres → DEL product:{id}
          stampede fix: single-flight lock (SET lock:product:{id} NX PX 3000) + short wait/poll
```

## Stack & libraries
| Concern | Library |
|---|---|
| HTTP | `fastify` |
| DB | `pg` or `drizzle-orm` |
| Cache | `ioredis` |
| Metrics | `prom-client` (+ Grafana) |
| Load test | `k6` |
| Alternative | Python FastAPI + `redis-py` + `asyncpg` |

## Milestones
- [ ] Seed 10k products; endpoint `GET /products/:id` with a 200 ms artificial delay
- [ ] Baseline k6 run: record p50/p95 and DB queries per second
- [ ] Add cache-aside with a 60 s TTL; rerun and compare
- [ ] `PUT /products/:id` updates Postgres and deletes the cache key; prove no stale reads
- [ ] Reproduce a stampede: expire a hot key while 500 VUs hammer it; count DB queries
- [ ] Fix with single-flight (Redis `SET NX` lock; waiters poll briefly)
- [ ] Add TTL jitter (60 s ± 10 s) for bulk-loaded keys
- [ ] Expose cache hit ratio and DB query count as Prometheus metrics
- [ ] Write a short report: before/after numbers and what each fix bought

## Done when
Hit ratio > 95% under steady load, a hot-key expiry causes ~1 DB query instead of hundreds, and writes are never followed by stale reads.

## Stretch goals
Stale-while-revalidate · an in-process LRU (`lru-cache`) as an L1 in front of Redis · negative caching for missing ids.
