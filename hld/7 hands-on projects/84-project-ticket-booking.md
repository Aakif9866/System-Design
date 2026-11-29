---
title: "Project: Ticket Booking with Seat Holds & a Waiting Room"
group: Hands-on Projects
tone: project
level: Advanced
difficulty: Advanced
stack: Next.js · Postgres · Redis · k6
kind: project
tagline: Survive a flash sale: atomic seat holds with TTL, a DB unique constraint, and a virtual waiting room.
---
## What you'll build
A concert booking site with an interactive seat map. Holds expire after 5 minutes, payment confirms the booking, and a waiting room admits users at a fixed rate during a simulated flash sale with 10,000 virtual users.

## What you'll learn
[BookMyShow HLD](/hld/61-bookmyshow-hld/) · [Thundering herd](/hld/31-thundering-herd/) · [Concurrency control](/hld/15-concurrency-control/) · [Distributed locks](/hld/56-distributed-locks-fencing/) · [BookMyShow LLD](/lld/53-bookmyshow/)

## Architecture
```text
 users ─▶ waiting room (Redis sorted set by arrival; admit N/min, signed admission token)
          └─▶ booking app
                hold: Lua script — all requested seats free? → SET seat:{show}:{seat} user NX EX 300 for each
                confirm: payment (mock) → INSERT bookings ... UNIQUE(show_id, seat_id) → release holds
                seat map: cached snapshot + Redis key checks; SSE pushes seat changes
```

## Stack & libraries
| Concern | Library |
|---|---|
| App | `next` |
| DB | `drizzle-orm` + Postgres |
| Holds, queue | `ioredis` (Lua via `defineCommand`) |
| Live seat map | Server-Sent Events |
| Tokens | `jose` (signed admission JWT) |
| Load test | `k6` (10k VUs, scenario with ramp) |

## Milestones
- [ ] Shows and seats schema; seat map UI
- [ ] Naive booking (check then insert); reproduce double booking with k6
- [ ] Add `UNIQUE(show_id, seat_id)`; handle the conflict error gracefully
- [ ] Redis holds with a Lua script (all-or-nothing for multiple seats) and 5-minute TTL
- [ ] Confirm flow re-checks the hold, then inserts; refund path if the hold expired
- [ ] Live seat updates via SSE
- [ ] Waiting room: queue position page, admission rate limiter, signed token required by booking APIs
- [ ] k6 flash sale: 10k users for 2k seats; zero double bookings, stable p95
- [ ] Write up what broke first and how you fixed it

## Done when
The k6 flash sale books every seat exactly once, the database never sees a duplicate, and the waiting room keeps the app's latency stable.

## Stretch goals
Bot protection (Turnstile/CAPTCHA) · seat-hold extension on payment start · per-user ticket limits.
