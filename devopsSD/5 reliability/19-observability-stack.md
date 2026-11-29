---
title: Building an Observability Stack
group: Reliability
tone: creational
level: Intermediate
tagline: OpenTelemetry instrumentation, collectors, Prometheus, Loki, Tempo and Grafana wired into one workflow.
---
## The reference stack
```text
 apps (OTel SDKs: traces, metrics, logs; trace_id in every log line)
   └─▶ OpenTelemetry Collector (per node / gateway): batch, sample, redact, route
          ├─▶ metrics → Prometheus / Mimir / Thanos (long-term)
          ├─▶ logs    → Loki (or Elasticsearch/OpenSearch)
          └─▶ traces  → Tempo / Jaeger
 Grafana: dashboards + alerting, linking metric → trace → logs by trace_id
```
Managed alternatives: Datadog, New Relic, Grafana Cloud, Honeycomb, cloud-native tools.

## Instrumentation priorities
1. Auto-instrumentation for HTTP, DB, queue clients (free spans and RED metrics).
2. Business metrics (orders/min, payment success rate).
3. Structured JSON logs with request/trace ids; no PII.
4. Exemplars: link a latency histogram bucket to an example trace.

## Dashboards that help at 3 a.m.
One overview per service: RED (rate, errors, duration p50/p95/p99), saturation (CPU, memory, connections, queue lag), dependencies' health, recent deploy markers. Avoid 40-panel dashboards nobody reads.

## Cost control
Telemetry can cost more than the app: sample traces (tail-based: keep errors and slow ones), drop debug logs in prod, limit metric label cardinality, set retention tiers.

## Interview questions
<details><summary>Why put an OpenTelemetry Collector between apps and backends?</summary>

It decouples apps from vendors, batches and retries, applies sampling and redaction centrally, and lets you change backends without redeploying apps.

</details>
<details><summary>Head-based vs tail-based sampling?</summary>

Head-based decides at the start of a trace (cheap, may drop interesting traces); tail-based decides after seeing the whole trace (keep errors/slow ones, needs buffering).

</details>
<details><summary>What links logs to traces?</summary>

Including the trace and span ids in every log line, so tools can jump between them.

</details>

## Takeaway
Instrument with OpenTelemetry, route through a collector, store metrics/logs/traces in fit-for-purpose backends, correlate by trace id, and control telemetry cost.
