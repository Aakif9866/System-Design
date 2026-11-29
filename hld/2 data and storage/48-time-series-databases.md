---
title: Time-Series Databases
group: Data & Storage
tone: creational
level: Intermediate
tagline: Store billions of timestamped points (metrics, IoT, prices) with compression, downsampling and retention.
---
## The idea in one line
**Time-series data is append-heavy, queried by time range, and loses value with age. TSDBs (Prometheus, InfluxDB, TimescaleDB) are built around exactly that.**

## What a data point looks like
```text
 metric: http_requests_total   labels: {service="checkout", status="500"}   value: 1027   at: 2026-11-29T10:00:00Z
 a "series" = metric + one unique combination of labels
```

## Why a general-purpose DB struggles
Millions of inserts per second, queries like "p95 latency per service over the last 6 hours in 1-minute buckets", and old data that should shrink or disappear.

## How TSDBs cope
- **Append-only, time-partitioned chunks** (e.g. 2-hour blocks): writes are sequential; dropping old data = deleting old chunks.
- **Compression:** delta-of-delta for timestamps and XOR for floats (Gorilla) bring points down to ~1–2 bytes.
- **Downsampling / rollups:** keep raw data for days, 1-minute averages for weeks, hourly for years.
- **Retention policies** delete automatically.
- **Label indexes** find series by labels fast.

## The cardinality trap
Every unique label combination is a new series. Labels like `user_id` or `request_id` create millions of series and kill the database. Keep labels bounded (service, region, status); put unbounded data in logs or traces.

## Interview questions
<details><summary>Why not store metrics in Postgres?</summary>

You can at small scale (TimescaleDB is Postgres-based). At high ingest rates you need time-chunked storage, specialised compression and retention that a vanilla row store lacks.

</details>
<details><summary>What is high cardinality and why is it bad?</summary>

Too many unique label combinations; each becomes a series with its own index entries and memory, exploding cost.

</details>
<details><summary>Pull vs push metrics collection?</summary>

Prometheus pulls (scrapes /metrics endpoints, easy to see what's down); push (StatsD, OTLP) suits short-lived jobs and serverless.

</details>

## Takeaway
Append by time, compress hard, downsample old data, delete on schedule, and keep label cardinality bounded.
