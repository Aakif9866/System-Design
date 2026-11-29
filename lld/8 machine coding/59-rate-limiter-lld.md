---
title: Rate Limiter (LLD)
group: Machine Coding
tone: project
level: Intermediate
tagline: Per-client limits with pluggable algorithms behind one interface, thread-safe and testable with an injected clock.
---
## Requirements
- `allow(clientId)` returns true/false.
- Different tiers have different limits (free: 5/min, premium: 100/min).
- Algorithm is pluggable: **token bucket**, **sliding window log**.
- Thread-safe; time is injectable for tests.

## Design
```text
 RateLimiterService
   ├── map<clientId, unique_ptr<Limiter>>      (created on first use by LimiterFactory per tier)
   ├── Clock (interface) ◁── SystemClock, FakeClock        ← DIP: deterministic tests
   └── Limiter ◁── TokenBucket(cap, refillPerSec), SlidingWindowLog(limit, window)   ← Strategy
```
The HLD topic explains the algorithms and distributed versions (Redis + Lua); this is the in-process object design interviewers ask you to code.

## Interview questions
<details><summary>Why inject a clock?</summary>

Tests can advance time instantly and deterministically instead of sleeping.

</details>
<details><summary>How do you avoid unbounded memory for many clients?</summary>

Evict idle limiters (LRU or TTL on last access); a full token bucket for an idle client is equivalent to a fresh one.

</details>
<details><summary>How would you make it distributed?</summary>

Keep the interface; implement `RedisTokenBucket` that runs the refill-and-take logic atomically in a Lua script.

</details>

## Takeaway
One `Limiter` interface, per-client instances from a factory, and an injected clock make the rate limiter clean and testable.
