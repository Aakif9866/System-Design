---
title: "Project: News Feed with Hybrid Fan-out"
group: Hands-on Projects
tone: project
level: Advanced
difficulty: Advanced
stack: Next.js · Postgres · Redis · BullMQ
kind: project
tagline: Follow users, post updates, and serve a feed using fan-out on write for normal users and pull for celebrities.
---
## What you'll build
A mini Twitter: posts, follows, a home timeline in Redis built by fan-out workers, a celebrity threshold switching to fan-out on read, and cursor pagination.

## What you'll learn
[Twitter timeline](/hld/59-twitter-timeline/) · [Instagram](/hld/58-instagram/) · [Caching](/hld/13-caching-strategies/) · [API design & cursors](/hld/44-api-design/)

## Architecture
```text
 POST /posts ─▶ Postgres posts ─▶ enqueue fanout(postId)
 fan-out worker: followers of author (skip if author.followers > 10k) ─▶ LPUSH feed:{follower} postId; LTRIM 0 799
 GET /feed?cursor ─▶ Redis feed ids + recent posts of followed celebrities ─▶ merge by time ─▶ hydrate (post cache) ─▶ response
```

## Stack & libraries
| Concern | Library |
|---|---|
| App/API | `next` |
| DB | `drizzle-orm` + Postgres |
| Feeds & post cache | `ioredis` (lists, `MGET`) |
| Fan-out jobs | `bullmq` |
| Seeding | `@faker-js/faker` |
| Alternative | Go + Redis + NATS |

## Milestones
- [ ] Schema: users, follows (both directions indexed), posts with time-sortable ids
- [ ] Seed 10k users with a power-law follower distribution (a few with 50k followers)
- [ ] Naive pull feed with SQL; measure p95
- [ ] Fan-out on write via BullMQ into capped Redis lists
- [ ] Hydrate ids with a post cache (`MGET`), falling back to Postgres
- [ ] Celebrity threshold: no fan-out; merge their recent posts at read time
- [ ] Cursor pagination over the merged feed
- [ ] Skip fan-out for inactive users; rebuild lazily on next visit
- [ ] Compare write amplification and read latency: pull vs push vs hybrid (table in README)

## Done when
Feed reads are fast for everyone, celebrity posts don't trigger 50k writes, and you can show the measured trade-offs.

## Stretch goals
Ranking by engagement · deleting posts from feeds · real-time "new posts" banner over SSE.
