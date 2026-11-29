---
title: Back-of-the-Envelope for LLM Apps
group: Foundations
tone: concept
level: Intermediate
tagline: Estimate tokens, cost per request, monthly bills, throughput and GPU needs before you build.
---
## The four numbers
1. **Tokens per request** (input + output).
2. **Requests per day** (DAU × requests per user).
3. **Price per million tokens** (input and output differ; check the provider's current price list).
4. **Latency** ≈ time to first token + output tokens ÷ output speed.

## Worked example: a support chatbot
- 200k DAU × 5 messages = **1 M requests/day** (~12/s average, ~40/s peak).
- Per request: system prompt 2,000 + retrieved docs 3,000 + history 1,500 = **6,500 input**; **400 output** tokens.
- Daily tokens: 6.5 B input, 0.4 B output.
- At an illustrative mid-tier price of $2 / M input and $10 / M output: 6,500 × $2 + 400 × $10 = **$17,000 per day** (~$510k/month).

## The levers (and their rough effect)
| Lever | Effect on that bill |
|---|---|
| **Prompt caching** of the 2,000-token system prompt + tools (cache reads cost a fraction of normal input) | removes most of the stable-prefix cost |
| Retrieve 3 chunks instead of 10 | fewer input tokens, often better answers |
| Summarise/compact old history | caps the history term |
| Route easy questions to a small model (e.g. a Haiku-class tier, ~20× cheaper) | large savings if quality holds on your eval |
| Batch API for offline jobs | ~50% off for non-real-time work |
| Lower effort / shorter answers | fewer output tokens (the expensive ones) |

## Self-hosting a model: GPU math
- **Weights memory** ≈ parameters × bytes per parameter: 70 B params × 2 bytes (fp16) = **140 GB** → at least 2 × 80 GB GPUs; int4 quantisation ≈ 35 GB.
- **KV cache** grows with batch × context length (see the LLM serving lab).
- **Throughput**: a single GPU serving an 8 B model can produce thousands of tokens/s across a batch; one user sees ~50–150 tokens/s.
- Compare **$/1M tokens** of self-hosting (GPU hourly cost ÷ tokens produced per hour at realistic utilisation) with API prices. Self-hosting wins only at high, steady utilisation or for data-control reasons.

## Interview questions
<details><summary>What usually dominates LLM cost in RAG apps?</summary>

Input tokens: long system prompts, many retrieved chunks and growing history, multiplied by request volume. Caching and retrieval tuning attack this first.

</details>
<details><summary>How do you estimate latency for a 500-token answer?</summary>

Time to first token (prefill, often 0.3–1 s) plus 500 ÷ output speed (e.g. 80 tokens/s ≈ 6 s), so stream the answer.

</details>
<details><summary>When does self-hosting beat an API?</summary>

At sustained high utilisation, for strict data residency/control, or when a small fine-tuned model is good enough; otherwise APIs are cheaper once you count idle GPUs and operations.

</details>

## Takeaway
Tokens × requests × price gives the bill; caching, retrieval size, routing and output length are the biggest levers. Do the math before choosing models or GPUs.
