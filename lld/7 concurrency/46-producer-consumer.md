---
title: Producer–Consumer with a Bounded Blocking Queue
group: Concurrency
tone: structural
level: Intermediate
tagline: The most-asked concurrency LLD: producers add work, consumers take it, the queue applies back-pressure.
---
## The idea in one line
**A thread-safe queue with a fixed capacity: producers block when it's full, consumers block when it's empty.**

> A restaurant pass: cooks put plates on the counter (producers), waiters pick them up (consumers). If the counter is full, cooks wait; if it's empty, waiters wait.

## Design
```text
 Producer threads ──push()──▶ [ BoundedQueue<T>  capacity N ] ──pop()──▶ Consumer threads
                                 mutex m
                                 condition_variable notFull, notEmpty
                                 bool closed (graceful shutdown)
```
- `push`: wait on `notFull` until `size < capacity`, push, `notify_one(notEmpty)`.
- `pop`: wait on `notEmpty` until `!empty || closed`, pop, `notify_one(notFull)`.
- `close()`: set flag, `notify_all` both, so consumers drain the queue and exit cleanly.

## Why bounded?
An unbounded queue hides overload until memory runs out. A bound gives **back-pressure**: fast producers slow down to the consumers' pace. This is the in-process version of Kafka/SQS in HLD.

## Interview questions
<details><summary>Why two condition variables?</summary>

So producers wake only consumers and vice versa. With one CV you'd need notify_all and threads would wake for the wrong reason.

</details>
<details><summary>How do consumers know when to stop?</summary>

A `close()` flag (or a poison-pill item). pop() returns empty/false once the queue is closed and drained.

</details>
<details><summary>How does this relate to message queues?</summary>

Same pattern across machines: Kafka/SQS are the queue, services are producers/consumers, and bounded consumer lag is the back-pressure signal.

</details>

## Takeaway
Mutex + two condition variables + a capacity + a close flag = a correct producer–consumer queue.
