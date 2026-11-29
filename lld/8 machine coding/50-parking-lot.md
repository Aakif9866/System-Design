---
title: Parking Lot
group: Machine Coding
tone: project
level: Advanced
tagline: The most common LLD interview: floors, spot types, tickets, fee strategies and concurrency-safe allocation.
---
## Requirements
- Multiple floors; spots of type **Bike, Car, Truck** (a vehicle fits its own size or bigger).
- Entry: assign the nearest free fitting spot and issue a **ticket**. Exit: compute the **fee** and free the spot.
- Fee rules vary (hourly, flat weekend, per vehicle type), so they must be pluggable.
- Show free spots per floor (display board).

## Entities and design
```text
 ParkingLot «singleton» ◆──▶ * Floor ◆──▶ * Spot(id, type, vehicle*)
      │ park(vehicle) → Ticket          unpark(ticket) → fee
      ├── SpotAllocationStrategy  ◁── NearestFirst, SpreadAcrossFloors   ← Strategy
      ├── FeeStrategy             ◁── HourlyFee, FlatWeekendFee          ← Strategy
      └── observers: DisplayBoard                                        ← Observer
 Vehicle(plate, VehicleType)   Ticket(id, vehicle, spot, entryTime)
```

## Key decisions
- **Spot fits vehicle** rule lives in one function (`canFit`), not scattered `if`s.
- **Concurrency:** two cars must not get the same spot. Lock around "find + occupy" (one mutex per floor scales better than one global lock).
- Time is **passed in** (`park(v, now)`) so fees are testable.

## Interview questions
<details><summary>How do you make allocation thread-safe?</summary>

Make find-and-occupy atomic: a mutex per floor (or a global one to start), or a free-spot queue per type with an atomic pop.

</details>
<details><summary>How do you support EV charging spots?</summary>

Add an `ElectricSpot` type (or a capability flag) and an allocation rule that prefers it for EVs; no change to the fee or ticket logic.

</details>
<details><summary>Where would you use the Factory pattern?</summary>

Creating spots and vehicles from configuration (`SpotFactory::create(type)`).

</details>

## Takeaway
Floors own spots, strategies own policies (allocation, fees), and one lock guards find-and-occupy.
