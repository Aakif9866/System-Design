---
title: "Phase 9 — Testing, Load, Accessibility & Observability"
group: Ship
tone: creational
level: Advanced
kind: phase
tagline: Unit, integration, end-to-end, eval and load tests, plus tracing, dashboards and SLO alerts before launch.
---
## The test pyramid for SD Tutor
| Layer | Tool | Covers |
|---|---|---|
| Unit | Vitest | domain logic (state machine, graders, RRF, quota math) |
| Integration | Vitest + Testcontainers (Postgres, Redis) | repositories, retrieval SQL, job handlers |
| End-to-end | Playwright | sign in, complete topic, ask tutor (mocked AI), submit interview |
| AI evals | eval runner (Phase 6/7) | retrieval recall, answer faithfulness, grader agreement |
| Load | k6 | 100 concurrent learners: browse, search, tutor (AI stubbed + a small real sample) |
| Accessibility | axe (Playwright), Lighthouse | WCAG AA contrast, keyboard navigation, labels |

Mock the LLM in unit/e2e tests (deterministic fixtures); run a small real-model eval on a schedule to control cost.

## Observability
- OpenTelemetry in the Next.js server and worker: traces for each request and job, including spans for retrieval, AI calls (model, tokens, cost) and DB queries.
- Structured logs with trace ids; no PII or full prompts in general logs (store prompts only in the LLM trace tool with retention limits).
- Dashboards: RED per route, worker queue depth and job latency, AI tokens and cost per day/feature, cache hit rate, tutor feedback rate.
- SLOs: tutor availability 99.5%, tutor first token p95 < 2.5 s, grading completion p95 < 2 min; burn-rate alerts.

## Steps
1. Fill gaps in unit/integration tests to cover every domain rule.
2. Playwright suite with a mocked AI provider and an auth test helper.
3. axe checks in e2e and a Lighthouse CI budget (performance, accessibility ≥ 95).
4. k6 scenarios with thresholds; find and fix the first bottleneck.
5. OpenTelemetry setup + dashboards + SLO alerts (DevOps lab 34 applied).
6. Write runbooks for the top 5 alerts.

## Checklist
- [ ] Unit and integration tests for domain rules, retrieval and jobs
- [ ] Playwright e2e for all main journeys with a mocked AI
- [ ] Accessibility checks pass (axe, Lighthouse ≥ 95)
- [ ] k6 load test meets thresholds; bottleneck fixes documented
- [ ] Tracing across web and worker, with AI cost attributes
- [ ] Dashboards and SLO burn-rate alerts with runbooks
- [ ] AI eval suite running nightly with results tracked over time

## Done when
CI blocks regressions in code, accessibility and AI quality; you can trace any slow request end to end; alerts fire only for real user impact.

Related: [Evals](/ai/23-evals/) · [LLM observability](/ai/25-llm-observability/) · [Observability stack](/devops/19-observability-stack/) · [SLOs](/devops/20-slo-error-budgets-alerting/)
