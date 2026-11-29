---
title: "Lab: Observability Stack with an SLO Alert"
group: Hands-on Labs
tone: project
level: Intermediate
difficulty: Intermediate
stack: OpenTelemetry · Grafana LGTM · Prometheus · k6
kind: project
tagline: Instrument a service with OpenTelemetry, view metrics, logs and traces together, and alert on SLO burn rate.
---
## What you'll build
Instrument one service with OpenTelemetry, run the Grafana LGTM stack locally (Loki, Grafana, Tempo, Mimir/Prometheus), build a RED dashboard, define an SLO, and create burn-rate alerts. Then inject failures and watch the alert fire.

## What you'll learn
[Observability stack](/devops/19-observability-stack/) · [SLOs & error budgets](/devops/20-slo-error-budgets-alerting/) · [Observability (HLD)](/hld/57-observability/) · [Chaos engineering](/devops/22-chaos-engineering/)

## Stack & libraries
`@opentelemetry/sdk-node` + auto-instrumentations, `grafana/otel-lgtm` all-in-one image, Toxiproxy or a fault-injection flag, k6.

## Milestones
- [ ] Run `grafana/otel-lgtm` with Docker; open Grafana
- [ ] Add OTel auto-instrumentation to the service; send traces, metrics and logs via OTLP
- [ ] Put trace ids in structured logs; jump from a trace to its logs in Grafana
- [ ] RED dashboard: request rate, error rate, p50/p95/p99 latency, plus deploy annotations
- [ ] Define SLI (non-5xx and < 300 ms) and a 99.5% SLO over 7 days
- [ ] Multi-window burn-rate alert rules (fast and slow burn)
- [ ] Inject 10% errors and 500 ms latency; confirm the right alerts fire and resolve
- [ ] Write a one-page runbook linked from the alert

## Done when
You can go from an alert to the slow trace to the exact log lines in under a minute, and burn-rate alerts fire only for meaningful degradations.

## Stretch goals
Tail-based sampling in the OTel Collector · exemplars on latency histograms · SLO tooling (Sloth / Pyrra) to generate rules.
