---
title: Design a Metrics & Monitoring System
group: Case Studies
tone: project
level: Advanced
tagline: Collect millions of metrics per second, store them compactly, query dashboards fast, and alert reliably.
kind: case-study
---
## Requirements
Collect metrics from 100k hosts/services (CPU, latency, error counts), dashboards with arbitrary time ranges, alert rules ("p99 > 500 ms for 5 min"), 1 year retention with lower resolution for old data. Ingest ~10 M points/s.

## Architecture
```text
 services (client libs / OTel) ─▶ collectors/agents ─▶ Kafka (buffer, decouple) ─▶ ingesters
                                                                         └─▶ TSDB (sharded by series hash; replicated)
                                                                               hot: raw 15 s points (days)
                                                                               cold: rollups 1 min / 1 h in object storage
 query service (PromQL-like): fan-out to shards, merge, cache recent results ─▶ dashboards (Grafana)
 alert evaluator: runs rules every 30–60 s ─▶ alert manager (dedupe, group, silence, route) ─▶ PagerDuty/Slack
```

## Deep dives
- **Push vs pull**: Prometheus-style pull gives "target down" for free and back-pressure; push suits short-lived jobs. At very large scale, agents push to a queue.
- **Storage**: time-series compression (delta-of-delta, XOR), chunks per 2 h, label inverted index (`service="checkout"` → series ids). See *Time-Series Databases*.
- **Cardinality limits**: reject or drop series with unbounded labels (user_id) at ingestion.
- **Downsampling**: background jobs compute min/max/avg/count rollups; queries over long ranges read rollups.
- **Alerting must be more available than what it monitors**: run evaluators redundantly, dedupe in the alert manager, and alert if metrics stop arriving ("dead man's switch").

## Interview questions
<details><summary>Why put Kafka between collectors and storage?</summary>

It absorbs ingest spikes and storage outages without losing data, and lets several consumers (storage, real-time alerting) read the same stream.

</details>
<details><summary>How do long-range dashboards stay fast?</summary>

Queries over weeks/months read pre-aggregated rollups instead of raw points, plus result caching.

</details>
<details><summary>How do you avoid alert storms?</summary>

Group related alerts, deduplicate, add `for:` durations to require persistence, use inhibition (a datacentre-down alert suppresses its children) and alert on SLO burn rate.

</details>

## Takeaway
Buffer ingest through Kafka, store in a sharded compressed TSDB with rollups, cap cardinality, and keep alerting redundant and deduplicated.
