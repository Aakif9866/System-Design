---
title: Prompting vs RAG vs Fine-Tuning
group: ML System Design
tone: creational
level: Intermediate
tagline: A decision guide: what each technique changes, what it costs, and how they combine.
---
## What each one changes
| Technique | Changes | Best for | Cost/effort |
|---|---|---|---|
| **Prompting** | instructions and examples in context | behaviour, format, tone, task framing | minutes, zero infra |
| **RAG** | knowledge available at query time | private, changing, citable facts | an ingestion + retrieval pipeline |
| **Fine-tuning** | model weights | consistent style/format, narrow skills, smaller/cheaper models for a task | data prep, training, evaluation, hosting |
| **Tools** | abilities (actions, live data, calculation) | anything requiring current data or side effects | APIs + security |

## Decision path
1. Can a **well-written prompt** with a few examples do it? Ship that, with an eval.
2. Missing **knowledge**? Add **RAG** (or tools for live data).
3. Still failing on **format/style/skill** with many examples, or need **cheaper/faster** at scale? Consider **fine-tuning** (often of a smaller model, or distillation from a large one).
4. Combine: a fine-tuned model can still use RAG and tools.

## Common mistakes
- Fine-tuning to teach facts that change (they go stale and can't be cited or permissioned).
- Skipping the eval, so you can't tell whether fine-tuning helped.
- Over-long prompts replacing retrieval (pay for irrelevant tokens every call).
- Using RAG for things that are really instructions (put rules in the system prompt).

## Interview questions
<details><summary>A company wants the model to know its product catalogue. Fine-tune or RAG?</summary>

RAG (or a search tool): the catalogue changes, needs exact facts, prices and availability, and benefits from citations.

</details>
<details><summary>When is fine-tuning clearly worth it?</summary>

A narrow, high-volume task with a stable target format where a smaller tuned model matches a large prompted model at much lower cost/latency.

</details>
<details><summary>Can you combine them?</summary>

Yes: prompts set behaviour, RAG supplies facts, tools provide actions, and fine-tuning bakes in format or cost efficiency.

</details>

## Takeaway
Prompt for behaviour, RAG for knowledge, tools for actions, fine-tuning for format/efficiency, always measured against an eval.
