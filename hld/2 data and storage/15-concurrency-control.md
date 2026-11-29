---
title: Concurrency Control — Optimistic, Pessimistic & Two-Phase Locking
group: Data & Storage
tone: creational
level: Advanced
tagline: Stop two users from booking the same seat — with locks, versions and isolation levels.
source: Shrayansh · Concurrency Control + Two Phase Locking (2PL)
---
## The problem
Two users read "seat 12A available", both book it. Two transfers read balance ₹1000, both subtract → one update is lost. Concurrency control keeps concurrent transactions correct.

## Anomalies (what can go wrong)
| Anomaly | What happens |
|---|---|
| **Dirty read** | read another transaction's uncommitted data |
| **Non-repeatable read** | read the same row twice, get different values |
| **Phantom read** | re-run a range query, new rows appear |
| **Lost update** | two read-modify-writes, one overwrites the other |

## Isolation levels (SQL standard)
| Level | Dirty | Non-repeatable | Phantom |
|---|---|---|---|
| Read uncommitted | ✗ possible | possible | possible |
| Read committed (Postgres default) | prevented | possible | possible |
| Repeatable read (MySQL default) | prevented | prevented | possible* |
| Serializable | prevented | prevented | prevented |

Higher isolation = more correctness, less concurrency.

## Pessimistic locking — "assume conflict, lock first"
`SELECT ... FOR UPDATE` takes an **exclusive lock**; others wait. **Shared (read) locks** allow many readers, **exclusive (write) locks** allow one writer.
- ✅ Safe for high-contention data (last few seats, hot inventory).
- ❌ Waiting, lower throughput, **deadlocks** (A locks row 1 waits for row 2, B locks row 2 waits for row 1) — DBs detect and abort one.

## Optimistic locking — "assume no conflict, verify at commit"
Add a `version` column:
```sql
UPDATE seats SET status='BOOKED', version=version+1
WHERE seat_id='12A' AND version=7;     -- 0 rows updated → someone else won, retry/fail
```
- ✅ No locks held, great throughput when conflicts are rare.
- ❌ Lots of retries under high contention.

## Two-Phase Locking (2PL) — how databases guarantee serializability
1. **Growing phase** — acquire locks, release none.
2. **Shrinking phase** — release locks, acquire none.

**Strict 2PL** (used in practice): hold all exclusive locks until commit/abort → no cascading aborts. Still can deadlock.

**MVCC** (Postgres, MySQL InnoDB): readers see a snapshot of old versions so **reads don't block writes** — most modern DBs combine MVCC with locking for writes.

## Distributed systems
Across services you can't use DB row locks → **distributed locks** (Redis Redlock, ZooKeeper/etcd) with TTLs + fencing tokens, or design for optimistic concurrency with versions/ETags.

## Interview questions
<details><summary>Optimistic vs pessimistic locking?</summary>

Optimistic checks a version at commit and retries on conflict (good for low contention); pessimistic locks before reading (good for high contention).

</details>
<details><summary>What is two-phase locking?</summary>

Acquire locks in a growing phase and release only in a shrinking phase; strict 2PL holds write locks until commit, giving serializability.

</details>
<details><summary>What does MVCC give you?</summary>

Readers see a consistent snapshot without blocking writers.

</details>

## Takeaway
Low contention → optimistic (versions). High contention → pessimistic (locks). Databases use strict 2PL + MVCC underneath.
