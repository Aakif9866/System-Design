---
title: Elevator System
group: Machine Coding
tone: project
level: Advanced
tagline: Several cars, hall and cabin requests, a dispatcher strategy and the SCAN (elevator) algorithm.
---
## Requirements
- N floors, M elevators. Hall calls (floor + direction) and cabin calls (destination).
- A **dispatcher** chooses which elevator serves a hall call.
- Each elevator serves requests efficiently: keep going in one direction while there are stops ahead (**SCAN / LOOK**), then reverse.
- States: **Idle, MovingUp, MovingDown, Maintenance**.

## Design
```text
 ElevatorController ◆──▶ * Elevator(id, floor, direction, state, set<int> upStops, downStops)
   │ requestHall(floor, dir) → DispatchStrategy.pick(elevators, floor, dir)
   │ step() → each elevator moves one floor, opens doors at stops
   └── DispatchStrategy ◁── NearestIdleOrSameDirection, LeastLoaded       ← Strategy
 Elevator state: Idle / MovingUp / MovingDown / Maintenance                 ← State
```

## The LOOK algorithm
Keep two sorted sets of stops: above and below. While moving up, stop at each floor in `upStops` in ascending order; when none remain above, reverse and serve `downStops` descending. No starvation, far fewer direction changes than first-come-first-served.

## Dispatcher scoring (simple and explainable)
cost = distance, plus a penalty if the car moves away from the caller or is busy in the opposite direction; pick the lowest cost; skip cars in maintenance.

## Interview questions
<details><summary>Why not serve requests first-come-first-served?</summary>

The car zig-zags across the building; total travel and wait times explode. LOOK serves everything on the way.

</details>
<details><summary>How do you handle an elevator going into maintenance?</summary>

Mark it unavailable to the dispatcher and re-dispatch its pending hall calls to other cars.

</details>
<details><summary>How would you test it?</summary>

Drive a discrete `step()` clock with scripted requests and assert positions/stops; no real time needed.

</details>

## Takeaway
Dispatcher (Strategy) picks the car; each car runs LOOK over sorted stop sets; a discrete step clock keeps it testable.
