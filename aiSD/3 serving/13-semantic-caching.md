---
title: Prompt Caching & Semantic Caching
group: Serving
tone: structural
level: Intermediate
tagline: Two different caches: reuse the processed prompt prefix, and reuse whole answers for similar questions.
---
## 1. Prompt (prefix) caching — provider-side
Most requests share a long, stable prefix: system prompt, tool definitions, a big document. Providers can cache the processed prefix so later requests reuse it at a fraction of the input price and with lower latency.

**Design rules**
- It's a **prefix match**: any byte change invalidates everything after it. Order: tools → system → messages.
- Put stable content first; volatile content (timestamps, user names, per-request ids) **after** the cached part.
- Silent invalidators: `now()` in the system prompt, unsorted JSON, tool lists that change order.
- Verify with the usage fields (cached-read token counts); zero means something keeps changing.

```text
 [tools][system prompt][product catalogue 20k tokens] ← cached  |  [conversation][new question] ← not cached
```

## 2. Semantic caching — your side
Store (question embedding → answer). For a new question, embed it; if a stored question is similar above a threshold, return the stored answer without calling the LLM.
```text
 "how to reset password"  ≈ 0.96 ≈  "how do I change my password?"  → cache hit, ~0 cost, ~20 ms
```
| Good fit | Bad fit |
|---|---|
| FAQ-style, high-repeat questions, public content | personalised answers ("my order status"), fast-changing data |

**Risks**: false hits (similar wording, different meaning: "cancel my order" vs "can I cancel an order?"), stale answers, leaking one user's answer to another. Mitigate with high thresholds, scoping keys by tenant/user/locale, TTLs, and evaluating hit quality.

## Exact-match caching
For deterministic calls (same prompt, temperature-insensitive tasks like classification), a plain hash → response cache is simplest and safest.

## Interview questions
<details><summary>Prompt caching vs semantic caching?</summary>

Prompt caching reuses the provider's processing of an identical prefix (still generates a fresh answer); semantic caching skips the model entirely by returning a stored answer for a similar question.

</details>
<details><summary>Why did my cache hit rate drop to zero?</summary>

Something in the prefix changes per request: a timestamp, request id, reordered tools/JSON. Move volatile content after the cache breakpoint.

</details>
<details><summary>How do you stop semantic caching from leaking data?</summary>

Scope cache entries by tenant/user and permission, only cache non-personal answers, and use strict similarity thresholds plus TTLs.

</details>

## Takeaway
Prompt caching is nearly free money if your prefix is stable; semantic caching saves whole calls but needs careful scoping and thresholds.
