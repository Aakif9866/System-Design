---
title: Design Ad-Click Aggregation
group: Case Studies
tone: project
level: Advanced
tagline: Count billions of ad clicks per minute exactly once for billing, with stream processing and reconciliation.
kind: case-study
---
## Requirements
Record ad clicks, show advertisers click counts per ad per minute with ~1 min latency, and produce **exact** counts for billing. ~1 B clicks/day, peaks of 50k/s. Filter bots and duplicate clicks.

## Architecture
```text
 click → redirect service (logs click, 302 to advertiser) ─▶ Kafka (clicks, partitioned by ad_id)
                                                              │
         stream job (Flink): dedupe by click_id → filter fraud → 1-min tumbling window per ad_id (event time + watermark)
                                                              │
                         ─▶ aggregates store (OLAP: ClickHouse/Druid, or Cassandra) ─▶ advertiser dashboard
 raw clicks ─▶ S3 data lake ─▶ nightly batch recount ─▶ reconcile with streaming results (billing source of truth)
```

## Getting the numbers right
- **Idempotency**: every click has a unique `click_id`; dedupe within a window (state) so retries/double-sends count once.
- **Exactly-once processing**: Flink checkpoints state with Kafka offsets; the sink writes idempotently (upsert by `(ad_id, minute)`), so replays don't double count.
- **Late events**: event-time windows + watermarks; allow some lateness and update aggregates.
- **Reconciliation**: the batch job over raw logs is the final authority for billing; differences trigger alerts.
- **Hot ads**: a viral ad overloads one partition → add a random suffix to the key and sum the sub-aggregates.

## Interview questions
<details><summary>Why keep raw clicks if you have aggregates?</summary>

To recompute after bugs, reconcile billing, investigate fraud, and build new aggregates later.

</details>
<details><summary>How do you avoid counting a click twice after a crash?</summary>

Dedupe by click_id, checkpoint state with offsets, and write aggregates with idempotent upserts.

</details>
<details><summary>How do you handle one extremely popular ad?</summary>

Split its key into N sub-keys for aggregation, then combine the partial counts.

</details>

## Takeaway
Kafka partitioned by ad, Flink with dedupe + event-time windows + checkpoints, idempotent sinks, and batch reconciliation for billing.
