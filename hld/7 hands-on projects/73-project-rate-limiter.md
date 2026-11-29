---
title: "Project: Redis Rate-Limiter Middleware"
group: Hands-on Projects
tone: project
level: Beginner
difficulty: Beginner
stack: TypeScript · Fastify · Redis
kind: project
tagline: Build token-bucket and sliding-window limiters as Fastify middleware backed by atomic Redis Lua scripts.
---
## What you'll build
An HTTP API protected by a rate-limiter plugin. Limits per API key and per IP, two algorithms (token bucket, sliding window), standard headers, and a load test proving it holds across several app instances.

## What you'll learn
[Rate limiting](/hld/22-rate-limiting/) · [Redis atomicity](/hld/56-distributed-locks-fencing/) · [API design & 429s](/hld/44-api-design/) · [Load balancing](/hld/05-load-balancer/)

## Architecture
```text
 k6 load ─▶ Nginx (round robin) ─▶ app-1, app-2, app-3 (Fastify + limiter plugin)
                                          └── EVALSHA token_bucket.lua ──▶ Redis
```

## Stack & libraries
| Concern | Library |
|---|---|
| HTTP server | `fastify` |
| Redis client | `ioredis` (supports `defineCommand` for Lua) |
| Config/validation | `zod` |
| Tests | `vitest` |
| Load testing | `k6` |
| Infra | Docker Compose (redis, nginx, 3 app replicas) |
| Python alternative | FastAPI + `redis-py` |

## Milestones
- [ ] Scaffold a Fastify app with a `/api/data` route and a health check
- [ ] Docker Compose with Redis and 3 app replicas behind Nginx
- [ ] Fixed-window limiter with `INCR` + `EXPIRE`; return `429` with `Retry-After`
- [ ] Token bucket in a Lua script (tokens + last refill timestamp in a hash, refill and take atomically)
- [ ] Sliding-window log with a sorted set (`ZADD`, `ZREMRANGEBYSCORE`, `ZCARD`) in Lua
- [ ] Per-key tiers (free 10/s, pro 100/s) loaded from config
- [ ] Add `X-RateLimit-Limit`, `X-RateLimit-Remaining` headers
- [ ] Unit tests with a fake clock; integration test against real Redis
- [ ] k6 test: 500 RPS across the 3 replicas, verify the global limit holds within 2%
- [ ] Decide and implement fail-open vs fail-closed when Redis is down

## Done when
Three replicas share one limit correctly under load, bursts are allowed up to the bucket size, and Redis downtime follows your documented policy.

## Stretch goals
Local in-memory pre-check to cut Redis calls · per-route costs (an expensive endpoint costs 5 tokens) · Prometheus metrics for allowed/rejected.
