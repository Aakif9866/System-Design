---
title: Model Gateway, Routing & Fallbacks
group: Serving
tone: structural
level: Intermediate
tagline: One internal endpoint in front of every model: auth, budgets, routing by task, retries, fallbacks and logging.
---
## The idea in one line
**A model gateway is an API gateway for LLM calls: every product team calls one internal service, which handles provider keys, routing, retries, fallbacks, caching, quotas and telemetry.**

## Why teams build one
- No provider keys scattered across services.
- **Per-team/user budgets and rate limits** in tokens and dollars.
- Swap or add models without touching product code.
- Central logging, tracing, PII redaction and evaluation sampling.

## Architecture
```text
 services ─▶ Model Gateway
               ├─ auth + tenant budget check (Redis token counters)
               ├─ policy: route by task/tier → e.g. small model for classification, large for reasoning
               ├─ semantic/prompt cache lookup
               ├─ provider adapter (Adapter pattern) ─▶ provider A / provider B / self-hosted vLLM
               │     retries with backoff on 429/5xx, timeouts, circuit breaker per provider
               ├─ fallback chain: primary model → secondary model/provider
               └─ usage log: tokens in/out, cost, latency, model, request id → billing + dashboards
```

## Routing strategies
| Strategy | How |
|---|---|
| Static by task | config maps "summarise-ticket" → model X, effort low |
| Cascade | try a cheap model; escalate if a confidence/validator check fails |
| Classifier router | a small model predicts difficulty, picks the tier |
| Latency/cost aware | send to whichever healthy provider meets the SLO cheapest |

**Measure before cascading**: the most capable model at a lower effort setting is often as good and cheaper overall than a multi-model cascade (and keeps one prompt cache).

## Fallbacks done right
Fallbacks must be **tested on your eval** (a fallback model may behave differently), respect the same output schema, and be visible in logs. Some providers also offer server-side fallbacks for specific failure types (for example, refusal fallbacks), which avoids hand-built retry logic.

## Interview questions
<details><summary>Why centralise LLM calls behind a gateway?</summary>

Key management, budgets, routing, retries/fallbacks, caching, PII handling and observability in one place instead of re-implemented in every service.

</details>
<details><summary>How do you enforce a per-team monthly budget?</summary>

Count tokens × price per request in a fast store (Redis), check before calling, and return 429/degrade when the budget is exhausted; reconcile with provider invoices.

</details>
<details><summary>What can go wrong with automatic fallbacks?</summary>

Different models produce different formats and quality; untested fallbacks silently degrade the product. Validate outputs and evaluate the fallback path.

</details>

## Takeaway
Put a gateway between products and models: adapters per provider, routing by task, budgets in tokens, resilient retries/fallbacks, and full usage logging.
