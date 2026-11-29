---
title: Deadlocks — Causes & Prevention
group: Concurrency
tone: structural
level: Advanced
tagline: Two threads each holding what the other needs, forever. Learn the four conditions and how to break them.
---
## The idea in one line
**A deadlock happens when threads wait for each other in a cycle, so none can proceed.**

> Two people in a narrow corridor, each politely waiting for the other to move first, forever.

## The four Coffman conditions (all must hold)
1. **Mutual exclusion**: resources can't be shared.
2. **Hold and wait**: a thread holds one lock while waiting for another.
3. **No preemption**: locks can't be taken away.
4. **Circular wait**: T1 waits for T2, T2 waits for T1.

Break **any one** and deadlock is impossible.

## Classic example: bank transfer
```text
 transfer(A → B): lock(A) … lock(B)
 transfer(B → A): lock(B) … lock(A)       → each holds one, waits for the other
```

## Prevention techniques
| Technique | Breaks |
|---|---|
| **Lock ordering**: always lock accounts in id order | circular wait |
| **`std::scoped_lock(a, b)`**: locks several mutexes with a deadlock-avoidance algorithm | circular wait |
| `try_lock` with back-off and retry | hold and wait |
| Single coarse lock (simple, slower) | removes the multiple-lock problem |
| Timeouts (`try_lock_for`) | lets a thread give up and report |

Related: **livelock** (threads keep reacting to each other without progress) and **starvation** (one thread never gets the lock).

## Interview questions
<details><summary>How would you detect a deadlock in production?</summary>

Thread dumps showing threads blocked on each other's locks; watchdogs on request latency; databases detect cycles in the wait-for graph and abort a victim.

</details>
<details><summary>Why does lock ordering work?</summary>

If every thread acquires locks in the same global order, a cycle in the wait-for graph can't form.

</details>
<details><summary>Deadlock vs livelock?</summary>

Deadlocked threads are blocked doing nothing; livelocked threads are busy (retrying) but still make no progress.

</details>

## Takeaway
Deadlock needs all four conditions; the practical fix is a global lock order or `std::scoped_lock` for multiple mutexes.
