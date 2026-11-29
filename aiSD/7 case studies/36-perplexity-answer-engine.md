---
title: Design an AI Answer Engine (Perplexity-style)
group: Case Studies
tone: project
level: Advanced
tagline: Search the live web, read sources, and stream a cited answer in seconds.
kind: case-study
---
## Requirements
User asks a question; system searches the web, reads the best sources, and streams a concise answer with inline citations within ~3–6 s. Follow-up questions keep context. Freshness matters (news, prices).

## Pipeline
```text
 question → query planner (small fast model): rewrite, split into sub-queries, detect freshness need
          → search API(s) / own index → top 20 URLs
          → fetch + extract main text in parallel (timeouts!, cache popular pages)
          → chunk + rank passages (BM25 + embeddings + reranker) → top 10 passages with source ids
          → answer model: "answer only from sources, cite [n]" → stream with citations
          → related questions (async, cheap model)
```

## Deep dives
- **Latency budget**: planning 300 ms, search 500 ms, fetch 1–2 s (parallel, hard timeouts, use whatever arrived), rerank 200 ms, first token at ~2.5 s. Start streaming as early as possible.
- **Caching**: search results and page extracts for popular queries; fresh queries bypass.
- **Citation faithfulness**: check each cited sentence is supported by its source (judge sampling in eval), penalise uncited claims.
- **Source quality**: domain reputation, recency, de-duplicate syndicated content.
- **Prompt injection from web pages**: pages are untrusted data; never let page text trigger tools or override instructions.
- **Cost**: small model for planning and related questions, larger model only for the final answer.

## Interview questions
<details><summary>How do you keep total latency low when fetching many pages?</summary>

Fetch in parallel with strict timeouts, proceed with the sources that returned, cache popular pages, and stream the answer as soon as possible.

</details>
<details><summary>How do you ensure citations are honest?</summary>

Constrain the model to the provided passages, require citation ids, and evaluate citation support with automated checks and judge sampling.

</details>
<details><summary>Why use different models for different steps?</summary>

Planning and suggestions are simple and latency-sensitive (small model); synthesis needs quality (larger model), optimising cost and speed.

</details>

## Takeaway
Plan → search → fetch in parallel → rerank passages → stream a cited answer, with strict time budgets and web content treated as untrusted.
