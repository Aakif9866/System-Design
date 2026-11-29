---
title: RAG Architecture (Retrieval-Augmented Generation)
group: Retrieval
tone: creational
level: Intermediate
tagline: Give the model the right facts at query time: ingestion, retrieval, prompt assembly, citations and freshness.
---
## The idea in one line
**RAG retrieves relevant snippets from your data and puts them in the prompt, so the model answers from your facts (with citations) instead of from memory.**

> An open-book exam: the model is the student, retrieval hands it the right pages.

## Why not just fine-tune or paste everything?
- Knowledge changes daily; re-training doesn't keep up. RAG updates by re-indexing a document.
- Pasting the whole corpus is impossible or expensive; retrieval sends only what's relevant.
- Citations let users verify answers, and permissions can be enforced per document.

## The two pipelines
```text
 INGESTION (offline / async)
 sources (docs, Notion, PDFs, DB rows) → parse → clean → chunk → embed → vector index (+ keyword index)
                                                              metadata: source, url, acl, updated_at

 QUERY (online, per request)
 question → (rewrite / expand) → embed → hybrid search (vector + BM25) → filter by ACL → rerank → top-k chunks
          → prompt: system rules + chunks with ids + question → LLM → answer with [citations] → stream to user
```

```viz rag
```

## Key design decisions
| Decision | Typical choice |
|---|---|
| Chunk size | 200–800 tokens with overlap, split on structure (headings) |
| Retrieval | hybrid (vector + BM25), then a reranker |
| k | 3–10 chunks after reranking |
| Freshness | event-driven re-ingestion (CDC/webhooks), not nightly full rebuilds |
| Permissions | store ACLs as metadata and filter **before** the LLM sees anything |
| Grounding | instruct "answer only from the context; say you don't know otherwise"; require citations |

## Failure modes
Wrong chunks retrieved (most common), right chunk missing from the index, chunk cut mid-thought, model ignores the context, stale documents, leaking documents the user may not see. Measure retrieval separately from generation (see *Retrieval Evaluation*).

## Interview questions
<details><summary>RAG or fine-tuning for a company knowledge base?</summary>

RAG: knowledge changes constantly, needs citations and per-user permissions. Fine-tuning teaches style/format/skills, not frequently changing facts.

</details>
<details><summary>Where do you enforce document permissions?</summary>

At retrieval time, filtering by the user's ACLs before results reach the prompt; never rely on the model to hide content.

</details>
<details><summary>Why rerank after retrieval?</summary>

First-stage search is fast but coarse; a cross-encoder reranker scores query–chunk pairs precisely, so the few chunks you send are the best ones.

</details>

## Takeaway
Ingest → chunk → embed → index offline; retrieve (hybrid) → filter → rerank → prompt with citations online. Most RAG quality problems are retrieval problems.
