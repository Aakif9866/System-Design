---
title: LLM Basics for Engineers
group: Foundations
tone: concept
level: Beginner
tagline: Tokens, context windows, prompts, sampling and the knobs that matter when you design around a model.
---
## Tokens
Models read and write **tokens**, chunks of text (roughly ¾ of an English word; code and non-English text often use more). Everything is priced and limited in tokens: **input tokens** (prompt, history, documents) and **output tokens** (the answer, usually several times more expensive per token).

## The context window
The maximum tokens a model can consider in one request (input + output). Current frontier models offer up to ~1M tokens, but:
- more context = more cost and latency on every call,
- relevant facts buried in a huge prompt can be used less reliably,
- so you still **retrieve** only what matters (RAG) and **trim/compact** long conversations.

## Anatomy of a request
```text
 system prompt   → role, rules, output format          (stable → cacheable)
 tools           → functions the model may call         (stable → cacheable)
 messages        → conversation: user / assistant turns  (grows each turn)
 max_tokens      → cap on the reply length
 model           → which model (bigger = smarter, slower, pricier)
```
Models are **stateless**: every request re-sends the whole conversation. That's why **prompt caching** (reusing the processed prefix) is a major cost and latency lever.

## Generation is sequential
Output is produced one token at a time, so **latency ≈ time-to-first-token + output tokens × per-token time**. Long answers are slow → stream tokens to the user as they're generated.

## Reasoning ("thinking")
Modern models can think before answering. More thinking = better on hard problems, more tokens and time. APIs expose an **effort** level to trade quality for cost/latency; use low effort for simple, high-volume routes.

## Structured outputs
For machine-consumed results, ask for JSON matching a schema (structured outputs / strict tool schemas) instead of parsing free text.

## Model tiers
Providers ship tiers: small/fast/cheap, medium/balanced, large/most capable. Example (Anthropic's current line): Claude Haiku 5.5, Claude Sonnet 5.5, Claude Opus 5.5. A common design: start with the most capable model to establish quality, then measure whether a cheaper tier or lower effort holds on your eval.

## Interview questions
<details><summary>Why are output tokens the main latency driver?</summary>

They're generated sequentially, one forward pass per token; input tokens are processed in parallel during prefill.

</details>
<details><summary>Why does a chat app get more expensive as conversations grow?</summary>

The full history is resent every turn, so input tokens grow linearly per turn (quadratically over the conversation) unless you cache the prefix or compact history.

</details>
<details><summary>When would you use structured outputs?</summary>

Whenever code consumes the result (classification labels, extracted fields, tool arguments) so it is guaranteed to parse and validate.

</details>

## Takeaway
Think in tokens: they set cost, latency and limits. Keep prompts stable for caching, stream long outputs, and choose model tier and effort per route.
