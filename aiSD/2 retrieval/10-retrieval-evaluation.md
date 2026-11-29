---
title: Evaluating Retrieval
group: Retrieval
tone: creational
level: Intermediate
tagline: Measure whether the right chunks come back before blaming the model: recall@k, MRR, nDCG and golden sets.
---
## Why measure retrieval separately
If the right chunk never reaches the prompt, no model can answer correctly. Separating retrieval metrics from answer metrics tells you **which half to fix**.

## Build a golden set
50–500 real questions, each labelled with the chunk(s)/documents that contain the answer. Sources: real user queries from logs, support tickets, SMEs; LLM-generated questions from chunks (then human-checked).

## Metrics
| Metric | Meaning |
|---|---|
| **Recall@k** | % of questions where a relevant chunk appears in the top k (most important for RAG) |
| Precision@k | % of the top k that are relevant (noise sent to the model) |
| **MRR** | average of 1 / rank of the first relevant result (is it near the top?) |
| nDCG@k | rank-aware score with graded relevance |
| Latency p95 | retrieval must leave time for generation |

## The experiment loop
```text
 change one thing (chunk size, hybrid weights, reranker, k, embedding model)
   → run golden set → compare recall@k / MRR / latency with the baseline → keep or revert
```
Then evaluate end-to-end answers (faithfulness to context, correctness, citation accuracy), often with an LLM judge calibrated against human labels (see *Evals*).

## Interview questions
<details><summary>Your RAG bot gives wrong answers. How do you debug?</summary>

Check retrieval first: for failing questions, was a relevant chunk in the top k? If not, fix chunking/search; if yes, fix the prompt, context ordering or model.

</details>
<details><summary>Why is recall@k the key RAG metric?</summary>

The model can only use what it's given; low recall caps answer quality no matter how good the model is.

</details>
<details><summary>How do you get a golden set without months of labelling?</summary>

Sample real queries, have an LLM propose relevant chunks, and let humans confirm; or generate questions from chunks and verify a subset.

</details>

## Takeaway
A golden set + recall@k/MRR turns "the bot feels worse" into a number, and tells you whether to fix retrieval or generation.
