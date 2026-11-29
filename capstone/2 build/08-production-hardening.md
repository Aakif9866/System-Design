---
title: "Phase 8 — Production Hardening"
group: Build
tone: creational
level: Advanced
kind: phase
tagline: Rate limits and token quotas, caching, idempotent writes, resilient AI calls, and graceful degradation.
---
## Goal
Make the app survive real traffic, abuse, provider hiccups and its own bugs without losing data or burning money.

## Hardening list
| Area | Implementation |
|---|---|
| Rate limiting | Redis token bucket per user and per IP in middleware; `429` + `Retry-After` |
| Token quotas | reserve estimated tokens before AI calls, reconcile with actual usage, daily caps per plan |
| AI resilience | SDK retries for 429/5xx, timeouts, circuit breaker around the provider, fallback model/grader tested on evals, clear user messages |
| Caching | ISR for content pages, Redis cache for search results and popular tutor questions (only non-personal answers, scoped and TTL'd) |
| Idempotency | progress toggles are PUT-style; interview submission uses the session version (optimistic locking); jobs keyed by idempotency keys |
| Background jobs | retries with exponential backoff, DLQ, alerts on DLQ growth |
| Input validation | zod on every API body; size limits on answers and chat messages |
| Security headers | CSP, HSTS, frame-ancestors, referrer policy; dependency audit in CI |
| Degradation | if AI is down: tutor shows "AI temporarily unavailable" + search results; grading queues until recovery |

## Steps
1. Middleware rate limiting with per-route limits.
2. Token quota service (reserve/refund) used by tutor and grader.
3. Wrap AI calls in one module with timeouts, retries, breaker and fallbacks; log every call's usage.
4. Optimistic locking on interview sessions (`WHERE id = ? AND version = ?`).
5. DLQ monitoring and a replay admin action.
6. Load-shedding: reject or queue when worker backlog exceeds a threshold.
7. Security headers and CSP; run an OWASP ZAP baseline scan.

## Checklist
- [ ] Rate limits enforced per user and IP with correct headers
- [ ] Token quotas reserve and reconcile; quota exhaustion degrades gracefully
- [ ] AI client module with timeouts, retries, circuit breaker and tested fallback
- [ ] Optimistic locking prevents double-submission races
- [ ] DLQ with alerting and replay
- [ ] Caching for search and pages with correct invalidation
- [ ] Security headers and a passing baseline security scan
- [ ] Chaos test: block the AI provider with Toxiproxy and verify degradation paths

## Done when
Blocking the AI provider, spamming requests, or double-submitting answers never corrupts data, never runs up the bill, and always shows the user something sensible.

Related: [Rate limiting](/hld/22-rate-limiting/) · [Fault tolerance](/hld/29-fault-tolerance-patterns/) · [Token quotas](/ai/15-token-rate-limits-quotas/) · [Concurrency control](/hld/15-concurrency-control/)
