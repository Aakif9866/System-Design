---
title: LLM Observability & Tracing
group: Quality & Safety
tone: hld
level: Intermediate
tagline: Trace every prompt, tool call, token and dollar so you can debug, evaluate and control cost in production.
---
## What to capture per request
- Prompt version, model, parameters (effort, max tokens), retrieved chunk ids
- Input/output/cached tokens, cost, latency (TTFT, total), stop reason
- Tool calls with arguments, results, durations, errors
- User/tenant, feature, session/trace id
- Feedback signals (thumbs, edits, escalations)

## Traces for agents and RAG
```text
 trace: "answer support question"  4.2 s  $0.012
  ├─ rewrite query        (small model)     180 ms
  ├─ hybrid search                           90 ms  → chunks [c12, c88, c301]
  ├─ rerank                                 120 ms
  ├─ generate             (main model)     3.6 s   in 5,820 / out 412 tokens, cache read 4,100
  └─ guardrail check                         60 ms
```
OpenTelemetry has emerging GenAI semantic conventions; LLM-specific tools (Langfuse, LangSmith, Arize Phoenix, Helicone) add prompt/version views, dataset building from traces, and judge scoring. Provider SDKs increasingly emit OTel spans too.

## Dashboards and alerts
Cost per feature/tenant/day, tokens per request trend, cache hit rate, p95 TTFT, error/429 rate, refusal rate, tool failure rate, and online eval scores. Alert on spend anomalies and quality drops, not just errors.

## Privacy
Prompts contain user data: redact PII before storage, restrict access, set retention limits, and honour deletion requests.

## Interview questions
<details><summary>A user says the bot gave a wrong answer yesterday. What do you need to debug it?</summary>

The trace: prompt version, retrieved chunks, model and parameters, tool calls and outputs. Then you can tell whether retrieval, the prompt, a tool or the model failed.

</details>
<details><summary>Which LLM metric often reveals a silent cost bug?</summary>

Prompt cache hit rate or input tokens per request jumping, e.g. after a change that put a timestamp in the cached prefix.

</details>
<details><summary>How do traces feed evals?</summary>

Failing or flagged production traces become new eval cases, closing the loop between production and testing.

</details>

## Takeaway
Trace every step with tokens, cost and versions; watch cost, cache and quality metrics; redact PII; turn bad traces into eval cases.
