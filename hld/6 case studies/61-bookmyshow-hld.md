---
title: Design BookMyShow / Ticketmaster (HLD)
group: Case Studies
tone: project
level: Advanced
tagline: Search shows, hold seats without double booking, survive flash-sale traffic, and confirm with payments.
kind: case-study
---
## Requirements
Browse movies/events by city, see seat maps, hold seats for ~10 minutes, pay, get a ticket. **No double booking**, ever. Must survive flash sales (a stadium concert: millions of users for 50k seats in minutes).

## High-level design
```text
 Clients ─▶ CDN (posters, static seat layouts) ─▶ API gateway (rate limit, bot protection)
              │
              ├─▶ Catalogue service ─▶ Postgres + Elasticsearch (movies, theatres, shows; heavily cached)
              ├─▶ Seat service ─▶ Redis seat holds (SET seat:{show}:{seat} user NX EX 600)
              │                └─▶ Postgres bookings (unique constraint on (show_id, seat_id))
              ├─▶ Booking service ─▶ Payment gateway (idempotency key) ─▶ confirm / release
              └─▶ Waiting-room service (flash sales): issues admission tokens at a controlled rate
 Kafka: BookingConfirmed ─▶ tickets (PDF/QR), email/SMS, analytics
```

## The double-booking defence (two layers)
1. **Hold**: atomic per-seat `SET NX EX` in Redis (all-or-nothing for multiple seats via a Lua script). Fast, handles the stampede.
2. **Commit**: the DB `UNIQUE(show_id, seat_id)` on confirmed bookings is the final guarantee, even if Redis misbehaves.

## Flash sales
- **Virtual waiting room**: users get a queue position; the system admits N users/minute into the booking flow.
- Pre-scale; serve everything static from CDN; aggressive caching of seat maps (seat availability can be slightly stale until you try to hold).
- Rate limits per user/IP + CAPTCHA against bots.

## Payment edge cases
Payment succeeds but the hold expired → re-check at confirm; if the seat was lost, refund automatically. Use idempotency keys so retries don't double charge.

## Interview questions
<details><summary>Why both Redis holds and a DB unique constraint?</summary>

Redis absorbs massive concurrent hold attempts quickly; the DB constraint is the durable source of truth that makes double booking impossible.

</details>
<details><summary>How do you hold 4 seats atomically?</summary>

A Lua script that checks all four keys are free and sets them together, or a DB transaction locking those rows.

</details>
<details><summary>What is a virtual waiting room?</summary>

A queue in front of the booking flow that admits users at a rate the backend can handle, turning a spike into a steady stream.

</details>

## Takeaway
Cache the catalogue, hold seats atomically with TTL, commit under a unique constraint, and gate flash sales with a waiting room.
