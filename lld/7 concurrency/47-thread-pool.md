---
title: Thread Pool
group: Concurrency
tone: structural
level: Advanced
tagline: Reuse a fixed set of worker threads for many small tasks, and get results back through futures.
---
## The idea in one line
**Creating a thread per task is expensive and unbounded. A pool starts N workers once; tasks go into a queue and idle workers pick them up.**

> A call centre: a fixed team of agents, a queue of callers. You don't hire a new agent per call.

## Design
```text
 submit(task) ──▶ queue<function<void()>> ──▶ worker 1 ┐
      │              (mutex + condition var)   worker 2 ├─ loop: wait, pop, run
      ▼                                        worker N ┘
 std::future<R>  ◀── packaged_task sets the result
```
- `submit(f, args...)` wraps the callable in a `std::packaged_task`, pushes it, returns its `std::future`.
- Workers loop: wait on the condition variable, pop a task, run it outside the lock.
- Destructor: set `stopping`, notify all, join every worker (finish queued tasks first).

## Sizing
- CPU-bound work: about `std::thread::hardware_concurrency()` threads.
- I/O-bound work: more threads (they spend time waiting), or async I/O.

## Interview questions
<details><summary>Why run the task outside the lock?</summary>

Holding the queue mutex while running a task would serialise all workers and block submit().

</details>
<details><summary>How do you return a result from a pooled task?</summary>

Wrap it in `std::packaged_task` and hand the caller its `std::future`; `future.get()` blocks until the result is ready (and rethrows exceptions).

</details>
<details><summary>What happens to queued tasks on shutdown?</summary>

A design choice: drain them (graceful, shown here) or discard them. Document it and make the destructor join workers.

</details>

## Takeaway
Fixed workers + task queue + futures. It's producer–consumer where the items are functions.
