---
title: Token-Based Rate Limits & Quotas
group: Serving
tone: structural
level: Intermediate
tagline: Requests per minute isn't enough for LLMs: limit tokens and dollars per user, team and provider.
---
## Why request counts fail
One request can be 50 tokens or 500,000. Limiting requests per minute lets a few huge prompts exhaust your provider limits and budget. LLM systems limit **tokens per minute (TPM)**, **requests per minute (RPM)** and **spend per period**.

## Three layers of limits
| Layer | Purpose |
|---|---|
| **Provider limits** | your account's RPM/TPM per model; exceed → 429 |
| **Per-tenant / per-user quotas** | fairness and pricing plans (free: 50k tokens/day) |
| **Budgets** | hard dollar caps per team/feature/month |

## Implementation
```text
 request → estimate input tokens (count_tokens / tokenizer) + reserve max output
         → token bucket per user in Redis (Lua: refill, check, deduct reservation)
         → call model → read actual usage → refund unused reservation
         → add cost to monthly budget counter → alert at 80%, block/degrade at 100%
```
- Reserve before, reconcile after: you don't know output length until the end.
- Use **priority queues**: interactive traffic beats batch jobs; batch work can go to batch APIs.
- **Graceful degradation** instead of hard failure: shorter answers, smaller model, cached answer, "try later".
- Handle provider 429s with backoff + jitter, respect `retry-after`, and spread load across models/regions where allowed.

## Interview questions
<details><summary>Why limit tokens instead of requests?</summary>

Cost and provider capacity scale with tokens; a single large request can equal thousands of small ones.

</details>
<details><summary>How do you rate-limit before knowing the output size?</summary>

Reserve the estimated input plus max output tokens up front, then refund the difference when actual usage is known.

</details>
<details><summary>What do you do when a team hits its budget?</summary>

Alert early, then degrade gracefully (cheaper model, cached answers, queue non-urgent work) or block with a clear error, per policy.

</details>

## Takeaway
Limit tokens and dollars, reserve-then-reconcile, prioritise interactive traffic, and degrade gracefully rather than failing hard.
