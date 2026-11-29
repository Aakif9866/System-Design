---
title: Hotel Booking System
group: Machine Coding
tone: project
level: Advanced
tagline: Room types, date-range availability, overlapping-booking checks, pricing rules and cancellations.
---
## Requirements
- Hotels have rooms of types (Standard, Deluxe, Suite) with nightly prices.
- Search availability for a **date range**; book a room; cancel with a refund policy.
- A room can't have two bookings with **overlapping** dates.
- Pricing varies (weekend surcharge, seasonal, member discount).

## Design
```text
 HotelService «facade»
   ├── Hotel ◆──▶ * Room(number, type, basePrice) ◆──▶ * Booking(id, guest, checkIn, checkOut, status)
   ├── search(type, in, out) → rooms with no overlapping CONFIRMED booking
   ├── PricingRule chain/list ◁── WeekendSurcharge, MemberDiscount     ← Strategy / Decorator
   └── CancellationPolicy ◁── FullRefundBefore48h, NonRefundable       ← Strategy
```

## The overlap rule (the one line everyone gets wrong)
Two stays `[a1, a2)` and `[b1, b2)` (check-out day exclusive) overlap **iff** `a1 < b2 && b1 < a2`. Back-to-back stays (check-out = next check-in) are fine.

## Interview questions
<details><summary>How do you prevent double booking under concurrency?</summary>

Check-and-insert atomically: a lock per room (in-process) or a DB constraint/transaction (exclusion constraint on a date range in Postgres).

</details>
<details><summary>Why model check-out as exclusive?</summary>

So a guest checking out on the 5th and another checking in on the 5th don't conflict, and nights = out − in.

</details>
<details><summary>How do you combine several pricing rules?</summary>

Apply a list of rules in a defined order to a base price (or wrap them as decorators); keep each rule a small class.

</details>

## Takeaway
Correct half-open date overlap, atomic check-and-book per room, and strategies for pricing and cancellation.
