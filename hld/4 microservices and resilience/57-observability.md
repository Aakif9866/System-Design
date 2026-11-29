---
title: Observability — Logs, Metrics, Traces & SLOs
group: Microservices & Resilience
tone: behavioral
level: Intermediate
tagline: Know what your system is doing in production: the three signals, golden signals, and SLO-based alerting.
---
## The three signals
| Signal | Answers | Tools |
|---|---|---|
| **Metrics** (numbers over time) | *Is* something wrong? How much? | Prometheus, Grafana, Datadog |
| **Logs** (events with context) | *What* happened in this request? | Loki, ELK, CloudWatch |
| **Traces** (one request across services) | *Where* is the time/error? | OpenTelemetry, Jaeger, Tempo |

Glue them with a **request/trace id** in every log line, so you can jump from a latency spike → slow trace → exact logs.

## What to measure
- **Golden signals** (Google SRE): latency, traffic, errors, saturation.
- **RED** for services: Rate, Errors, Duration. **USE** for resources: Utilisation, Saturation, Errors.
- Use **percentiles** (p50, p95, p99), not averages: an average hides the 1% of users waiting 8 seconds.

## Distributed tracing
```text
 trace 7f3a ─ gateway 340ms
              ├─ auth 12ms
              ├─ order-svc 300ms
              │    ├─ postgres 40ms
              │    └─ payment-svc 250ms   ← the slow hop
              └─ ...
```
Each service creates **spans** and propagates context (`traceparent` header). **OpenTelemetry** is the vendor-neutral standard for all three signals. Sample traces (keep all errors and slow ones, a fraction of the rest).

## SLIs, SLOs and error budgets
- **SLI**: what you measure (fraction of requests < 300 ms and non-5xx).
- **SLO**: the target (99.9% over 30 days).
- **Error budget**: 0.1% = ~43 minutes/month of "allowed" badness. Budget left → ship faster; budget burnt → freeze risky changes and fix reliability.
- **Alert on symptoms and burn rate** (budget being spent too fast), not on every CPU blip. Every page must be actionable.

## Interview questions
<details><summary>Why use p99 instead of average latency?</summary>

Averages hide tail latency; at scale p99 is what many real users experience, and slow tails compound across service calls.

</details>
<details><summary>How do you find which microservice made a request slow?</summary>

Distributed tracing: look at the trace's span tree to see which span takes the time.

</details>
<details><summary>What is an error budget used for?</summary>

Balancing release speed and reliability: if the SLO's allowed failure budget is spent, reliability work takes priority over features.

</details>

## Takeaway
Metrics tell you that, traces tell you where, logs tell you why. Define SLOs, alert on burn rate, and propagate trace ids everywhere.
