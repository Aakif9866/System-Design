---
title: LLM Inference & Serving
group: Serving
tone: structural
level: Advanced
tagline: Prefill vs decode, KV cache, continuous batching and paged attention: why serving LLMs is a memory problem.
---
## Two phases of every request
| Prefill | Decode |
|---|---|
| process all input tokens in parallel | generate output tokens one at a time |
| compute-bound | **memory-bandwidth-bound** (each step reads all weights) |
| sets **time to first token (TTFT)** | sets **time per output token (TPOT)** |

## The KV cache
During decoding, attention needs keys/values of all previous tokens. Recomputing them every step is wasteful, so they're cached on the GPU: the **KV cache**. Its size grows with **batch × context length × layers × hidden size**, and it, not compute, usually limits how many requests fit on a GPU.

```viz llm-serving
```

## Batching is the throughput lever
A decode step costs about the same for 1 or 32 sequences (it's dominated by reading weights), so serving many requests together multiplies throughput.
- **Static batching**: wait for a batch, run it to completion. Short requests wait for long ones.
- **Continuous (in-flight) batching**: requests join and leave the batch every step. Standard in vLLM, TGI, TensorRT-LLM.
- **Paged attention** (vLLM): KV cache stored in fixed-size pages like OS virtual memory, eliminating fragmentation so far more sequences fit.

## Other optimisations
**Prefix caching** (reuse KV for shared prompt prefixes; providers expose this as prompt caching) · **speculative decoding** (a small draft model proposes tokens, the big model verifies several at once) · **quantisation** (smaller weights, see *Quantisation & Distillation*) · **tensor/pipeline parallelism** across GPUs for big models · **chunked prefill** so long prompts don't stall decodes.

## SLOs to design for
TTFT (interactive chat wants < 1 s), TPOT (≥ ~30 tokens/s feels fluent), throughput (tokens/s per GPU), and cost per million tokens. They conflict: bigger batches raise throughput and lower cost but increase per-request latency.

## Interview questions
<details><summary>Why is decoding memory-bound?</summary>

Each generated token requires reading all model weights (and the KV cache) from GPU memory while doing relatively little arithmetic per byte.

</details>
<details><summary>What does continuous batching fix?</summary>

Requests no longer wait for the slowest member of a static batch; new requests join as others finish, keeping the GPU full and latency fair.

</details>
<details><summary>What limits concurrent requests per GPU?</summary>

Usually KV-cache memory: context length × batch size must fit beside the weights.

</details>

## Takeaway
Prefill sets TTFT, decode sets speed; the KV cache sets concurrency. Continuous batching + paged attention + prefix caching are the standard toolkit.
