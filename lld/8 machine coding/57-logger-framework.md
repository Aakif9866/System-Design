---
title: Logger Framework
group: Machine Coding
tone: project
level: Intermediate
tagline: Log levels, multiple sinks and formatters: Singleton + Chain of Responsibility + Strategy in one small library.
---
## Requirements
- Levels **DEBUG < INFO < WARN < ERROR**; messages below the configured level are dropped.
- Multiple destinations (**sinks**): console, file, remote. Each sink can have its own minimum level.
- Pluggable **format** (plain text, JSON).
- Thread-safe; one logger shared across the app.

## Design
```text
 Logger «singleton»  log(level, msg)
   ├── Formatter ◁── PlainFormatter, JsonFormatter               ← Strategy
   └── sink chain: ConsoleSink(DEBUG) → FileSink(INFO) → AlertSink(ERROR)   ← Chain of Responsibility (pipeline)
 Each sink: if (level >= minLevel) write(formatted); then pass to next
```
This is the classic "pipeline" flavour of Chain of Responsibility: every sink sees every message and decides for itself.

## Interview questions
<details><summary>Why a chain instead of a list of sinks?</summary>

A plain list works too; the chain lets a sink stop propagation (e.g. a filter sink dropping PII) and lets you reorder or insert sinks without touching the logger.

</details>
<details><summary>How do you keep logging from slowing requests?</summary>

Asynchronous logging: push records into a bounded queue consumed by a background thread (producer–consumer); drop or sample under pressure.

</details>
<details><summary>Why structured (JSON) logs?</summary>

Log platforms (Loki, ELK) can filter and aggregate fields like request_id and latency without regex parsing.

</details>

## Takeaway
Singleton entry point, strategy for format, chain of sinks with per-sink levels, mutex (or async queue) for thread safety.
