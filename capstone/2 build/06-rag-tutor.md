---
title: "Phase 6 — The RAG Tutor"
group: Build
tone: creational
level: Advanced
kind: phase
tagline: Chunk and embed the notes in the worker, retrieve with hybrid search, and stream cited answers in a chat UI.
---
## Goal
A chat where learners ask questions and get streamed answers grounded in the notes, with clickable citations to topic pages. This is AI lab 41 and lab 47, productionised.

## Design
```text
 ingestion (worker): changed topics → split by "## " headings → prepend "Track > Topic > Section" → embed (batched) → upsert chunks
 query (POST /api/tutor, SSE):
   auth + token quota check (Redis)
   → standalone question (cheap model rewrites follow-ups using the last turns)
   → embed → pgvector top 20 ∪ tsvector top 20 → RRF → top 6 chunks
   → prompt: cached system rules + numbered chunks + recent history + question
   → stream deltas to the client; collect citations [n] → map to topic URLs
   → save message, citations and usage (tokens, cost) ; thumbs up/down feedback
```

## Prompt rules (system prompt, kept stable for caching)
Answer only from the provided notes; cite chunk numbers; if the notes don't cover it, say so and suggest the closest topic; explain simply with an example; keep answers focused.

## Models and libraries
| Concern | Choice |
|---|---|
| Answer model | `claude-opus-5-5` via `@anthropic-ai/sdk` streaming (measure whether a lower effort setting holds on your eval) |
| Query rewriting | `claude-haiku-5-5` (fast, cheap) |
| Embeddings | Voyage AI API (or a local model) |
| Retrieval | pgvector HNSW + Postgres full-text, RRF in SQL or TypeScript |
| Chat UI | streaming SSE client, `react-markdown` + Shiki, citation chips |

## Steps
1. "chunk-and-embed" job with batching, retries and content hashes.
2. Retrieval function with hybrid search + RRF; unit-test with fixtures.
3. Golden set (40+ questions → expected topics) and an eval script for recall@6/MRR.
4. Streaming route handler; propagate client aborts to the upstream request.
5. Chat UI with conversations sidebar, stop/regenerate, citation chips linking to topics.
6. Verify prompt caching in `usage` (cache-read tokens > 0 on repeat requests).
7. Feedback buttons stored per message; failing answers become eval cases.

## Checklist
- [ ] Chunks embedded and indexed for all topics; re-ingest is incremental
- [ ] Hybrid retrieval with RRF; recall@6 ≥ 85% on the golden set
- [ ] Streaming tutor endpoint with quotas, abort handling and usage logging
- [ ] Chat UI with citations, conversation history, stop and regenerate
- [ ] Follow-up questions rewritten into standalone queries
- [ ] Prompt caching confirmed in usage metrics
- [ ] Refusal/no-answer path tested ("not covered in the notes")

## Done when
Answers are grounded and cited, first token arrives in under 2 seconds, and the retrieval eval passes in CI.

Related: [RAG architecture](/ai/05-rag-architecture/) · [Hybrid search](/ai/08-hybrid-search-reranking/) · [Streaming](/ai/14-streaming-responses/) · [Prompt caching](/ai/13-semantic-caching/)
