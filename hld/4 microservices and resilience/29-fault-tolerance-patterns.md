---
title: Fault Tolerance — Circuit Breaker, Retry, Bulkhead, Timeout
group: Microservices & Resilience
tone: behavioral
level: Advanced
tagline: Stop one slow dependency from taking down your whole system.
source: Shrayansh · Circuit Breaker, Retry, Bulkhead, Rate Limiter (Fault Tolerance series)
---
## The problem — cascading failure
Payment service gets slow. Order service threads wait on it → all threads busy → Order service stops responding → the gateway's threads wait on Order → the whole site is down because of one dependency.

## 1. Timeout
Never wait forever. Every remote call gets a deadline (e.g. 500 ms). The foundation for everything else.

## 2. Retry (with exponential backoff + jitter)
Transient failures (network blip, leader election) often succeed on retry.
```text
 attempt 1 → fail → wait 100ms ± jitter
 attempt 2 → fail → wait 200ms ± jitter
 attempt 3 → fail → wait 400ms ± jitter → give up
```
- **Backoff** avoids hammering a struggling service; **jitter** avoids synchronised retry storms.
- Retry only **idempotent** operations (or use idempotency keys), only on retryable errors (timeouts, 503) — not 400s.
- Limit total attempts; retries at every layer multiply (3 × 3 × 3 = 27 calls!).

## 3. Circuit breaker
Like an electrical breaker: after too many failures, stop calling the dependency for a while and **fail fast**.
```text
            failures ≥ threshold
  CLOSED ─────────────────────▶ OPEN  (reject immediately, return fallback)
    ▲                             │ after cool-down
    │ trial calls succeed         ▼
    └──────────────────────── HALF-OPEN (allow a few trial calls)
                 trial fails → back to OPEN
```
Benefits: callers stop wasting threads, the failing service gets breathing room to recover, users get a fast **fallback** (cached data, default response, "try later").

```viz circuit-breaker
```

## 4. Bulkhead
> Ships have watertight compartments; one leak doesn't sink the ship.

Isolate resources per dependency: separate thread pools / connection pools / semaphores. If calls to Recommendations hang, they exhaust only *their* pool of 10 threads; Checkout's pool keeps working.

## 5. Rate limiter (client side)
Cap how fast you call a fragile dependency (see *Rate Limiting*).

## Putting it together
`Bulkhead( RateLimiter( CircuitBreaker( Retry( Timeout( call ) ) ) ) )` + fallback. Libraries: **Resilience4j** (Java), Polly (.NET), or the service mesh (Istio/Envoy) does it for you.

## Interview questions
<details><summary>Why add jitter to retries?</summary>

Without it, clients retry in sync and create waves that overload the recovering service.

</details>
<details><summary>Describe the circuit breaker states.</summary>

Closed (calls flow), Open (fail fast after too many failures), Half-open (trial requests decide whether to close or re-open).

</details>
<details><summary>What does a bulkhead protect against?</summary>

One slow dependency consuming all threads/connections; separate pools contain the damage.

</details>

## Takeaway
Timeouts bound waiting, retries handle blips, circuit breakers stop hammering failures, bulkheads contain damage. The C++ implements breaker + retry + bulkhead.
