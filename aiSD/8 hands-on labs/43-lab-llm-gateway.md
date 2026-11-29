---
title: "Lab: LLM Gateway with Budgets & Fallbacks"
group: Hands-on Labs
tone: project
level: Advanced
difficulty: Advanced
stack: TypeScript · Fastify · Redis · Postgres
kind: project
tagline: One internal endpoint for all model calls: routing by task, token budgets per team, retries, fallbacks and usage analytics.
---
## What you'll build
A gateway service exposing `POST /v1/generate {task, input}`. It picks a model and effort per task from config, enforces team budgets in tokens and dollars, retries and falls back on failures, and logs usage for a cost dashboard.

## What you'll learn
[Model gateway](/ai/12-model-gateway-routing/) · [Token rate limits](/ai/15-token-rate-limits-quotas/) · [Cost optimisation](/ai/27-cost-optimization/) · [Fault tolerance (HLD)](/hld/29-fault-tolerance-patterns/) · [Adapter pattern](/lld/16-adapter/)

## Architecture
```text
 POST /v1/generate (team API key)
  → resolve task config: { model, effort, max_tokens, schema }
  → budget check: Redis token bucket per team + monthly $ counter
  → provider adapter → model call (timeout, retry with backoff on 429/5xx)
  → on failure: fallback model from config (tested!) → validate output schema
  → usage row: team, task, model, tokens in/out/cached, cost, latency, status → Postgres → dashboard
```

## Stack & libraries
| Concern | Library |
|---|---|
| HTTP | `fastify` |
| Provider SDK | `@anthropic-ai/sdk` (adapter interface so others can be added) |
| Budgets | `ioredis` (Lua for atomic reserve/refund) |
| Usage store | Postgres + `drizzle-orm` |
| Validation | `zod` |
| Dashboard | Grafana on Postgres, or a small Next.js page |

## Milestones
- [ ] Task config file mapping tasks to model/effort/max_tokens/output schema
- [ ] Provider adapter interface; first implementation with the Anthropic SDK
- [ ] Team API keys and per-team token bucket (reserve estimated tokens, refund after)
- [ ] Monthly dollar budget with alerts at 80% and degrade/block at 100%
- [ ] Timeouts, retries with jitter, circuit breaker per provider/model
- [ ] Fallback chain per task; run the task's eval on the fallback before enabling it
- [ ] Structured output validation; one repair attempt on invalid output
- [ ] Usage logging and a cost-by-team-and-task dashboard
- [ ] Load test with k6; verify budgets hold under concurrency

## Done when
Teams can't exceed budgets under load, provider failures trigger tested fallbacks, and every call appears in the cost dashboard.

## Stretch goals
Semantic cache plug-in (lab 42) · prompt version registry · shadow-testing a new model on 5% of traffic.
