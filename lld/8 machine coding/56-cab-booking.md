---
title: Cab Booking (Uber / Ola)
group: Machine Coding
tone: project
level: Advanced
tagline: Riders, drivers, nearest-driver matching, ride lifecycle states and surge pricing strategies.
---
## Requirements
- Drivers go online with a location; riders request a ride from A to B.
- Match the **nearest available** driver (within a radius); driver accepts → ride starts → ends → fare charged.
- Ride states: **REQUESTED → ACCEPTED → IN_PROGRESS → COMPLETED / CANCELLED**.
- Fare = base + per-km, multiplied by **surge** when demand is high (pluggable).

## Design
```text
 RideService «facade»
   ├── DriverRegistry: online drivers + locations
   ├── MatchingStrategy ◁── NearestDriver, HighestRated          ← Strategy
   ├── PricingStrategy  ◁── StandardPricing, SurgePricing        ← Strategy (+ Decorator for surge)
   └── rides: Ride(id, rider, driver, from, to, status)          ← State machine
 Driver(id, name, location, available, rating)   Rider(id, name)   Location(x, y)
```

## Matching at scale
Scanning all drivers is O(n). In HLD use a **geo index** (geohash / quadtree / H3 cells): look up the rider's cell plus neighbours, then rank those few drivers. The LLD keeps `MatchingStrategy` as the seam where that index plugs in.

## Interview questions
<details><summary>How do you stop two riders getting the same driver?</summary>

Mark the driver unavailable atomically when offering the ride (lock or compare-and-set on `available`); on decline or timeout, release and try the next driver.

</details>
<details><summary>Why model the ride as a state machine?</summary>

Only certain transitions are valid (can't complete before start, can't cancel after completion). Explicit states prevent impossible flows.

</details>
<details><summary>How would you implement surge?</summary>

`SurgePricing` wraps a base pricing (Decorator) and multiplies by demand/supply in the area.

</details>

## Takeaway
Strategies for matching and pricing, an explicit ride state machine, and an atomic "claim driver" step.
