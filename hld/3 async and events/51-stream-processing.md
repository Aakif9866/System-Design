---
title: Stream Processing & Windowing
group: Async & Events
tone: structural
level: Advanced
tagline: Compute on events as they arrive: windows, event time vs processing time, watermarks and exactly-once.
---
## The idea in one line
**Batch processing answers questions about yesterday; stream processing answers them continuously, seconds after events happen (live dashboards, fraud alerts, surge pricing).**

## Building blocks
```text
 Kafka topic (clicks) ─▶ stream job (Flink / Kafka Streams / Spark Structured Streaming)
                            filter → key by ad_id → window(1 min) → count → sink (Redis, DB, another topic)
```

## Windows
| Window | Shape | Example |
|---|---|---|
| **Tumbling** | fixed, non-overlapping (10:00–10:01, 10:01–10:02) | clicks per minute |
| **Sliding/hopping** | fixed size, overlapping (5 min every 1 min) | moving average |
| **Session** | gaps of inactivity close the window | user browsing sessions |

## Event time vs processing time
A phone goes through a tunnel and sends its 10:00:30 click at 10:03. **Event time** (when it happened) is what you usually want; **processing time** (when it arrived) is easier but wrong for late data.
**Watermarks** say "I believe all events up to 10:01 have arrived", letting the job close the 10:00 window; events arriving after the watermark are **late** (drop, or update the result with allowed lateness).

## State and exactly-once
Aggregations keep **state** (counts per key). Flink snapshots state with **checkpoints** aligned with Kafka offsets, so after a crash it restores state and replays from the matching offset: effectively **exactly-once** results inside the pipeline. Writing to external systems still needs idempotent or transactional sinks.

## Lambda vs Kappa
- **Lambda**: a batch layer (accurate, slow) + a speed layer (fast, approximate), merged. Two codebases.
- **Kappa**: everything is a stream; reprocess history by replaying the log. One codebase; the modern preference.

## Interview questions
<details><summary>Why use event time with watermarks?</summary>

Events arrive late and out of order; event-time windows give correct counts, and watermarks decide when a window is complete enough to emit.

</details>
<details><summary>How does Flink recover without double counting?</summary>

Periodic checkpoints store operator state together with source offsets; on failure it restores both and replays from those offsets.

</details>
<details><summary>Tumbling vs sliding windows?</summary>

Tumbling windows don't overlap (each event counted once); sliding windows overlap (an event belongs to several windows).

</details>

## Takeaway
Key by entity, aggregate in event-time windows, close windows with watermarks, and checkpoint state with offsets for exactly-once results.
