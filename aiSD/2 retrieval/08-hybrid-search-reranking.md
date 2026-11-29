---
title: Hybrid Search & Reranking
group: Retrieval
tone: creational
level: Intermediate
tagline: Combine keyword (BM25) and vector search, fuse the results, then rerank with a cross-encoder.
---
## Why both
| Vector search | Keyword (BM25) search |
|---|---|
| understands meaning, synonyms, paraphrases | exact terms: error codes, SKUs, names, acronyms |
| "can't log in" ≈ "authentication failure" | "ERR_CONN_RESET", "iPhone 15 Pro", "RFC 7231" |
| weak on rare exact tokens | weak on paraphrases |

Real queries contain both kinds, so production RAG runs **both** and merges. (BM25 itself is covered in the HLD topic [Search & Inverted Index](/hld/47-search-inverted-index/).)

## Fusing results: Reciprocal Rank Fusion (RRF)
Scores from BM25 and cosine aren't comparable, so fuse by **rank**:
```text
 RRF(doc) = Σ over result lists  1 / (60 + rank_in_list)
 doc ranked #1 by vector and #4 by BM25 → 1/61 + 1/64
```
Simple, robust, no tuning of score scales.

## Reranking
```text
 query ─▶ BM25 top 50 ┐
        ─▶ vector top 50 ┴─ RRF → top 50 ─▶ cross-encoder reranker scores (query, chunk) pairs ─▶ top 5 ─▶ LLM
```
- First stage: cheap, recall-oriented (bi-encoders compare precomputed vectors).
- **Cross-encoder reranker** reads query and chunk together: much more accurate, too slow for millions, perfect for 50 candidates. Hosted (Cohere/Voyage rerank) or open models (bge-reranker).
- An LLM can also rerank or filter, at higher cost.

## Query-side tricks
Query rewriting (fix typos, expand acronyms, turn chat follow-ups into standalone questions), multi-query (search several rephrasings), HyDE (embed a hypothetical answer), metadata extraction ("2025 invoices" → date filter).

## Interview questions
<details><summary>Why fuse by rank instead of score?</summary>

BM25 scores and cosine similarities live on different, query-dependent scales; ranks are comparable.

</details>
<details><summary>Bi-encoder vs cross-encoder?</summary>

Bi-encoders embed query and document separately (fast, precomputable, used for retrieval); cross-encoders process the pair jointly (accurate, slow, used for reranking a short list).

</details>
<details><summary>Why rewrite follow-up questions in a chat?</summary>

"What about the premium plan?" means nothing alone; rewriting it with conversation context into a standalone query makes retrieval work.

</details>

## Takeaway
Retrieve wide with BM25 + vectors, fuse with RRF, rerank narrow with a cross-encoder, and clean up queries before searching.
