---
title: Cost Optimisation for LLM Systems
group: Quality & Safety
tone: hld
level: Intermediate
tagline: Cut the bill without hurting quality: free wins first, then measured trade-offs, judged per completed task.
---
## Measure first
Break spend down by feature, model and token type (input, cached input, output). Track **cost per completed task**, not per request: a cheaper call that needs three retries isn't cheaper.

## Free wins (no quality trade-off)
1. **Prompt caching**: stable prefix first, volatile content last; verify cache-read tokens.
2. **Input hygiene**: fewer, better retrieved chunks; trim tool results; compact long histories.
3. **Output hygiene**: ask for the length you need; structured outputs instead of verbose prose.
4. **Batch APIs** for offline work (often ~50% cheaper).
5. **Loop hygiene** for agents: stop conditions, no repeated reads, budgets.

## Trade-offs (measure on your eval)
| Lever | Notes |
|---|---|
| Lower effort / less thinking | big savings on simple routes; keep higher effort for hard ones |
| Smaller model tier for some routes | e.g. classification on a Haiku-class model; check quality per route |
| Routing/cascades | compare against "best model at lower effort" first; cascades lose cache reuse across models |
| Semantic caching | only for repeatable, non-personal answers |
| Self-hosting / distillation | for steady, high-volume narrow tasks |

## Guardrails on spend
Per-team budgets and alerts in the model gateway, anomaly detection (a bug in a loop can burn thousands per hour), and dashboards of cost per feature.

## Interview questions
<details><summary>Your LLM bill doubled overnight. Where do you look?</summary>

Input tokens per request and cache hit rate (a broken cache prefix), request volume (a retry loop or bot), output length, and which feature/tenant changed.

</details>
<details><summary>Why judge cost per completed task?</summary>

Cheaper settings can increase retries, escalations or failed tasks, raising the true cost.

</details>
<details><summary>What would you try before building a multi-model cascade?</summary>

The most capable model at lower effort on the same tasks: often equal quality, simpler, and it keeps one prompt cache.

</details>

## Takeaway
Caching and token hygiene first, measured trade-offs second, budgets and anomaly alerts always, and judge everything by cost per completed task.
