---
title: The Scope of AI in System Design
group: Foundations
tone: concept
level: Beginner
tagline: Where AI fits in a system, what it changes about classic design, and the map of this track.
---
## The idea in one line
**AI system design is ordinary system design (APIs, queues, caches, databases) plus a new kind of component that is slow, expensive, probabilistic and sometimes wrong. Most of the work is building safely around that component.**

## Two ways AI shows up
| AI as a component | AI-native system |
|---|---|
| a feature inside a normal product: summarise a ticket, suggest a reply, classify a transaction | the product *is* the model: a chat assistant, a coding agent, an answer engine |
| one call in a workflow, easy to fall back if it fails | the whole UX depends on model quality, latency and cost |
| example: Zomato auto-tags reviews | example: ChatGPT, Perplexity, Copilot |

## What changes compared with classic HLD
| Classic component | LLM component |
|---|---|
| deterministic: same input → same output | **non-deterministic**: outputs vary; correctness is statistical |
| latency in ms | latency in **seconds** (and grows with output length) → streaming UX |
| cost per request ≈ zero | cost per request = **tokens** → budgets, caching, model routing |
| tested with unit tests | tested with **evals** (datasets + graders) |
| inputs are data | inputs can carry **instructions** → prompt injection is a security boundary |
| scaled with CPUs | scaled with **GPUs** or an API provider's rate limits |

## The building blocks you'll meet
```text
 user ─▶ gateway (auth, rate/token limits) ─▶ orchestrator (workflow or agent loop)
                                                ├─▶ retrieval: embeddings + vector/keyword search ─▶ your data
                                                ├─▶ tools: APIs, DBs, code execution (via function calling / MCP)
                                                ├─▶ model gateway: routing, fallbacks, caching ─▶ LLM providers / self-hosted GPUs
                                                └─▶ guardrails (input/output checks)
            evals + tracing + cost tracking around everything
```

## Classic ML is still AI
Recommendations, ranking, fraud detection and forecasting predate LLMs and still run most of the internet's "AI". They share a pipeline shape: data → features → training → serving → monitoring. Module 6 covers them.

## Roadmap of this track
Foundations → Retrieval (RAG) → Serving LLMs → Agents & tools → Quality & safety → Classic ML systems → Case studies → Hands-on labs.

## Interview questions
<details><summary>How is designing an LLM feature different from a normal API feature?</summary>

Outputs are probabilistic, latency is seconds, every call costs tokens, quality is measured with evals rather than unit tests, and user content can manipulate the model, so you design for fallbacks, streaming, budgets, evaluation and guardrails.

</details>
<details><summary>When should you NOT use an LLM?</summary>

When a deterministic rule, a lookup or a small classifier solves it reliably and cheaply, or when errors are unacceptable and can't be checked.

</details>
<details><summary>What is the "simplest tier" principle?</summary>

Prefer a single model call, then a fixed workflow, and only use an autonomous agent when the task genuinely needs open-ended, multi-step decisions.

</details>

## Takeaway
Treat the model as a powerful but unreliable, slow and costly dependency, and apply everything you learned in HLD around it.
