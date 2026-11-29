---
title: "Project: URL Shortener + Click Analytics"
group: Hands-on Projects
tone: project
level: Intermediate
difficulty: Intermediate
stack: Next.js · Postgres · Redis · Redpanda
kind: project
tagline: A bit.ly clone with base62 codes, a Redis-cached redirect path, async click tracking and an analytics dashboard.
---
## What you'll build
Create short links, redirect in milliseconds, record every click asynchronously, and show a dashboard with clicks over time, top countries and referrers.

## What you'll learn
[URL shortener design](/hld/36-url-shortener/) · [Caching](/hld/13-caching-strategies/) · [Message queues](/hld/17-message-queues-kafka/) · [Unique IDs](/hld/45-unique-id-generation/) · [OLTP vs OLAP](/hld/49-oltp-olap-data-warehousing/)

## Architecture
```text
 browser ─▶ Next.js app
   POST /api/links ─▶ Postgres (links: id BIGINT, code, url, owner) ─ code = base62(id)
   GET /:code ─▶ Redis (code → url) ─miss→ Postgres ─▶ 302
                 └─ produce click event (code, ts, ip-country, referrer, ua) ─▶ Redpanda topic "clicks"
 click consumer (Node worker) ─▶ batch insert ─▶ clicks table / ClickHouse ─▶ dashboard queries
```

## Stack & libraries
| Concern | Library |
|---|---|
| App + API | `next` (route handlers) |
| ORM | `drizzle-orm` + `postgres` |
| Cache | `ioredis` |
| Events | `kafkajs` against Redpanda |
| Charts | `recharts` (or hand-written SVG) |
| Geo from IP | `geoip-lite` |
| Load test | `k6` |
| Alternative | Go (`chi`, `pgx`, `franz-go`) |

## Milestones
- [ ] Docker Compose: Postgres, Redis, Redpanda
- [ ] Links table and `POST /api/links` with URL validation; code = base62 of the row id
- [ ] Redirect route: Redis first, Postgres on miss, cache with TTL, return 302
- [ ] Custom aliases with a unique constraint and friendly conflict errors
- [ ] Produce a click event without slowing the redirect (fire-and-forget with a local buffer)
- [ ] Consumer that batches inserts every second (or 500 events)
- [ ] Dashboard: clicks per hour, top referrers, top countries
- [ ] Rate-limit link creation per user (reuse project 73)
- [ ] k6: 2,000 redirects/s; measure p95 with cache hit vs miss
- [ ] Expiring links: lazy check on redirect + nightly cleanup job

## Done when
Redirect p95 < 20 ms on cache hits, clicks show up in the dashboard within seconds, and the redirect path never waits on analytics.

## Stretch goals
ClickHouse for analytics · QR codes · Snowflake IDs instead of DB sequences · CDN caching of redirects (and what that costs analytics).
