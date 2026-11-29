---
title: Rate Limiting — Algorithms & Distributed Design
group: Async & Events
tone: structural
level: Intermediate
tagline: Token bucket, leaky bucket, fixed and sliding windows — protecting APIs from abuse and overload.
source: Piyush Garg · Master Rate Limiting + Shrayansh · Design Rate Limiter & Fault Tolerance
---
## Why
Stop abuse (brute-force logins, scraping, DDoS), protect downstream services from overload, enforce plan quotas (free = 100 req/min), and control cost.

## Where to put it
Client (can't trust it) → **API gateway / reverse proxy** (most common) → inside each service (fine-grained) . Limit by user id, API key, IP, or endpoint. Reject with **HTTP 429 Too Many Requests** + `Retry-After` and `X-RateLimit-Remaining` headers.

## The algorithms
| Algorithm | How | Pros | Cons |
|---|---|---|---|
| **Token bucket** | bucket holds up to *B* tokens, refilled at *r*/sec; each request takes one | allows short **bursts**, smooth average; used by AWS, Stripe | two params to tune |
| **Leaky bucket** | requests enter a FIFO queue drained at a fixed rate | perfectly smooth output | bursts queue up / are dropped; added latency |
| **Fixed window counter** | count per clock window (10:00–10:01) | simplest, O(1) memory | **boundary burst**: 100 at 10:00:59 + 100 at 10:01:00 = 200 in 2 s |
| **Sliding window log** | store timestamp of each request; count those in the last 60 s | exact | memory = O(requests) |
| **Sliding window counter** | `current + previous × overlap%` | near-exact, O(1) memory | approximation |

```text
 Fixed window boundary problem:
   |------ window 1 ------|------ window 2 ------|
                     100 ▲▲ 100       → 200 requests in ~1 second
```

```viz rate-limiter
```

## Distributed rate limiting
Many gateway instances must share counters:
- Central **Redis**: `INCR key` + `EXPIRE` (fixed window), or a Lua script for token bucket so read-modify-write is **atomic**.
- Race conditions: two instances read "99", both allow → use atomic ops / Lua.
- Latency: a Redis round trip per request; local token buckets synced periodically trade accuracy for speed.
- Redis down? Decide **fail-open** (allow, availability) or **fail-closed** (reject, safety).

## Rate limiting as fault tolerance
Inside microservices, a limiter on calls to a fragile dependency (Resilience4j `RateLimiter`) prevents you from overwhelming it — a sibling of bulkhead and circuit breaker.

## Interview questions
<details><summary>Why is token bucket the common default?</summary>

It allows short bursts while enforcing an average rate, with O(1) memory per client.

</details>
<details><summary>What is the fixed-window boundary problem?</summary>

Bursts at the end of one window and start of the next let through up to twice the limit.

</details>
<details><summary>How do you rate limit across many gateway instances?</summary>

Shared counters in Redis updated atomically (INCR or a Lua script).

</details>

## Takeaway
Token bucket is the default answer (bursts + average rate). Sliding window counter if you need accuracy with O(1) memory. Make it atomic when distributed.
