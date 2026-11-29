---
title: Distributed Locks & Fencing Tokens
group: Microservices & Resilience
tone: behavioral
level: Advanced
tagline: Let only one worker do a job across many machines, and stay safe when a lock holder pauses or dies.
---
## When you need one
Only one instance should run a cron job, process a given payment, or rebuild a cache entry. A `std::mutex` works inside one process; across machines you need a shared lock service.

## Redis lock (the common approach)
```text
 acquire: SET lock:job42 <random-token> NX PX 30000     (only if absent, auto-expire in 30 s)
 release: delete only if the value is still MY token   (Lua script: check-and-delete atomically)
```
- **TTL** prevents a dead holder from blocking forever.
- **Random token** prevents releasing someone else's lock after yours expired.

## The pause problem
```text
 Worker A acquires lock (TTL 30 s) → long GC pause / network stall for 40 s
 lock expires → Worker B acquires it → both A and B now write to storage  ✗
```
A TTL lock alone is not safe for correctness-critical work.

## Fencing tokens
The lock service returns a **monotonically increasing number** with each grant (token 33 for A, 34 for B). The storage **rejects writes with a token lower than the highest it has seen**. When A wakes up and writes with 33, it's refused.
- etcd/ZooKeeper provide this naturally (revision / zxid).
- Or put the check in the database: `UPDATE ... WHERE fence_token < 34`.

## Choosing
| Need | Use |
|---|---|
| efficiency (avoid duplicate work, occasional double run OK) | single Redis `SET NX PX` |
| correctness (money, exclusive ownership) | consensus store (etcd/ZooKeeper) + fencing tokens, or DB row lock / unique constraint |

Often you don't need a lock at all: an **idempotent** operation or a **unique constraint** in the database is simpler and safer.

## Interview questions
<details><summary>Why store a random value in the lock key?</summary>

So a client only deletes its own lock; if its lock expired and someone else acquired it, a blind DEL would release the other holder's lock.

</details>
<details><summary>What problem do fencing tokens solve?</summary>

A paused former lock holder writing after its lock expired; storage rejects its stale (lower) token.

</details>
<details><summary>What's an alternative to distributed locking?</summary>

Make the work idempotent, use a DB unique constraint/transaction, or partition work so each key has one owner (Kafka partitions).

</details>

## Takeaway
`SET NX PX` with a token is fine for efficiency; for correctness add fencing tokens from a consensus store, or avoid locks with idempotency and constraints.
