---
title: BookMyShow — Movie Ticket Booking
group: Machine Coding
tone: project
level: Advanced
tagline: Cities, theatres, shows and seats, with temporary seat locks so two people never book the same seat.
---
## Requirements
- Browse movies by city; theatres have screens; screens have shows; shows have seats (Silver/Gold/Recliner priced differently).
- Select seats → **hold** them for a few minutes → pay → confirm. Unpaid holds expire.
- Two users must never end up with the same seat.

## Design
```text
 BookingService «facade»
   ├── MovieCatalog (city → theatres → screens → shows)
   ├── SeatLockProvider ◁── InMemorySeatLock (TTL)          ← Strategy (Redis in HLD)
   ├── PaymentStrategy ◁── UPI, Card
   └── bookings: Booking(id, user, show, seats, status: HELD → CONFIRMED / EXPIRED)
 Show(movie, screen, start) ◆──▶ * ShowSeat(seat, price, status: FREE / HELD / BOOKED)
```

## The concurrency core
`holdSeats(show, seats, user)` must be **all-or-nothing and atomic**: check every seat is free, then mark all HELD with an expiry. In one process: a mutex per show. In HLD: Redis `SET seat:show:A5 user NX EX 300` per seat or a DB transaction with row locks.

## Interview questions
<details><summary>What if payment succeeds after the hold expired?</summary>

Re-check the hold at confirm time; if it's gone and the seat was re-sold, refund automatically. Keep the hold TTL a bit longer than the payment timeout.

</details>
<details><summary>Why lock seats per show, not globally?</summary>

Shows are independent; a per-show lock allows thousands of shows to book in parallel.

</details>
<details><summary>How do you handle a flash sale for a big movie?</summary>

HLD: virtual waiting room, rate limiting, Redis seat holds, async confirmation (see Thundering Herd).

</details>

## Takeaway
Seat state machine (FREE → HELD → BOOKED) + atomic all-or-nothing holds with expiry = no double booking.
