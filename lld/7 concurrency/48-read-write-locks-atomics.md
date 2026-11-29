---
title: Read-Write Locks & Atomics
group: Concurrency
tone: structural
level: Advanced
tagline: Let many readers in at once with shared_mutex, and use atomics with compare-and-swap for lock-free updates.
---
## The idea in one line
**Most data is read far more often than written. A read-write lock lets any number of readers in together, but a writer gets exclusive access.**

> A museum: many visitors can look at a painting at once, but restorers close the room while they work on it.

## std::shared_mutex (C++17)
```cpp
std::shared_lock  read(m);   // many at once
std::unique_lock  write(m);  // exclusive
```
Use it for config stores, caches and routing tables: read-heavy data that changes occasionally.
**Watch out:** writer starvation if readers never stop arriving; it's only faster when reads dominate and critical sections aren't tiny.

## Atomics and compare-and-swap (CAS)
`std::atomic<T>` gives indivisible operations. The building block of lock-free code is **CAS**:
```text
 compare_exchange(expected, desired):
   if value == expected → value = desired, return true
   else                 → expected = value, return false (someone else won; retry)
```
This is exactly **optimistic locking** from HLD (`UPDATE … WHERE version = 7`), inside one process.

## Memory ordering (one paragraph)
Default `memory_order_seq_cst` is safest. `relaxed` is fine for pure counters; `acquire`/`release` pairs publish data from one thread to another. Mention it, but don't hand-tune it in interviews.

## Interview questions
<details><summary>When is a read-write lock slower than a mutex?</summary>

When writes are frequent or critical sections are very short: a shared_mutex has more bookkeeping, and writers may starve.

</details>
<details><summary>What is the ABA problem?</summary>

A CAS sees value A, another thread changes it to B and back to A, and the CAS wrongly succeeds. Fixed with version counters or tagged pointers.

</details>
<details><summary>How does CAS relate to optimistic locking?</summary>

Both read a version, compute, then commit only if nobody changed it meanwhile; otherwise retry.

</details>

## Takeaway
shared_mutex for read-heavy shared state; atomics + CAS for simple lock-free updates; correctness first, then measure.
