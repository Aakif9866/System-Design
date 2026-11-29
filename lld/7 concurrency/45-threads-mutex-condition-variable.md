---
title: Threads, Mutexes & Condition Variables
group: Concurrency
tone: structural
level: Intermediate
tagline: Run work in parallel safely: protect shared data with a mutex and wait for events with a condition variable.
---
## The idea in one line
**Threads run at the same time and share memory. Any data touched by more than one thread, where at least one writes, must be protected, or you get a data race (undefined behaviour).**

> A shared whiteboard: a mutex is the single marker. Whoever holds it may write; everyone else waits.

## The toolkit (`<thread>`, `<mutex>`, `<condition_variable>`, `<atomic>`)
| Tool | Purpose |
|---|---|
| `std::thread` / `std::jthread` (C++20) | start a thread; `join()` waits for it (jthread joins automatically) |
| `std::mutex` | mutual exclusion around a critical section |
| `std::lock_guard` / `std::scoped_lock` | RAII lock: unlocks automatically, even on exceptions |
| `std::unique_lock` | lockable/unlockable guard, needed for condition variables |
| `std::condition_variable` | sleep until another thread says "something changed" |
| `std::atomic<T>` | lock-free single-variable updates (counters, flags) |

## Race condition, step by step
```text
 counter = 5
 Thread A: read 5          Thread B: read 5
 Thread A: write 6         Thread B: write 6     → one increment lost
```
`counter++` is read-modify-write: three steps, not one.

## Condition variables
```cpp
std::unique_lock lk(m);
cv.wait(lk, [&]{ return !queue.empty(); });   // releases m while sleeping, re-locks on wake
```
Always wait **with a predicate**: wake-ups can be spurious, and the predicate also handles "the event happened before I started waiting".

## Interview questions
<details><summary>What is a data race vs a race condition?</summary>

A data race is unsynchronised concurrent access with at least one write (undefined behaviour in C++). A race condition is any bug where the result depends on timing, even with locks (e.g. check-then-act).

</details>
<details><summary>Why use lock_guard instead of lock()/unlock()?</summary>

If the code between them throws or returns early, unlock is skipped and the mutex stays locked forever. RAII guards always release.

</details>
<details><summary>When is atomic enough instead of a mutex?</summary>

For a single variable updated independently (counters, flags). Invariants spanning several variables need a mutex.

</details>

## Takeaway
Shared + mutable = lock it. Use RAII guards, atomics for single counters, and condition variables with a predicate to wait.
