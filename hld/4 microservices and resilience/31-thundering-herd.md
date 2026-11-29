---
title: Thundering Herd — Ticket Booking at Scale
group: Microservices & Resilience
tone: behavioral
level: Advanced
tagline: When thousands of requests wake up for the same thing at once — and how to tame them.
source: Shrayansh · Thundering Herd Effect on Ticket Booking App
---
## What it is
**A huge number of clients/processes hit the same resource at the same instant**, overwhelming it, even though only one (or a few) needed to do the work.

## Where it shows up
1. **Cache expiry (cache stampede)** — `concert:123` expires; 50k concurrent requests miss and all query the DB.
2. **Flash sales / ticket drops** — sale opens at 12:00:00; millions click "Book" in the same second (Coldplay, IPL tickets, Tatkal).
3. **Retry storms** — a service blips, every client retries at the same fixed interval → synchronised waves.
4. **Service restart** — all clients reconnect at once.

## Fixes
### For cache stampedes
- **Request coalescing / single-flight:** the first miss takes a lock and loads from DB; others wait for that result instead of querying.
- **Jittered TTLs:** `ttl = 300 + random(0, 60)` so hot keys don't expire together.
- **Refresh-ahead / stale-while-revalidate:** serve the slightly stale value while one background job refreshes.
- Never-expire hot keys, updated by the write path.

### For flash sales
- **Virtual waiting room / queue:** admit users at a rate the backend can handle (token-based, like BookMyShow/Ticketmaster queues).
- **Rate limiting** per user/IP at the gateway; CAPTCHA against bots.
- **Pre-scale** infrastructure before the known event; serve static pages from CDN.
- **Seat reservation with TTL:** temporarily hold a seat (Redis `SET seat:12A user NX EX 300`) → atomic, no double booking; release if payment doesn't complete.
- **Async processing:** accept the booking request into a queue, confirm later.

### For retry storms
Exponential backoff **with jitter**, circuit breakers, client-side rate limits.

## Interview questions
<details><summary>What is the thundering herd problem?</summary>

Many clients hit the same resource at the same moment (cache expiry, sale start, synchronised retries).

</details>
<details><summary>How do you protect a flash sale?</summary>

Virtual waiting room, rate limiting, pre-scaling, atomic seat holds with TTL, async confirmation.

</details>
<details><summary>What is request coalescing?</summary>

The first miss loads the value; concurrent requests wait for that single result instead of hitting the DB.

</details>

## Takeaway
Thundering herd = synchronised demand. Break the synchronisation (jitter, queues) and collapse duplicate work (single-flight). The C++ shows single-flight in action.
