---
title: "Lab: RAG Tutor over These Notes"
group: Hands-on Labs
tone: project
level: Intermediate
difficulty: Intermediate
stack: TypeScript · Anthropic SDK · Postgres + pgvector
kind: project
tagline: Ingest this repo's markdown notes, retrieve with hybrid search, and stream cited answers. The core of the capstone.
---
## What you'll build
A command-line (then web) tutor that answers questions like "explain consistent hashing vs modulo hashing" from the `lld/`, `hld/`, `aiSD/` and `devopsSD/` notes, citing the exact topic files.

## What you'll learn
[RAG architecture](/ai/05-rag-architecture/) · [Chunking](/ai/06-chunking-strategies/) · [Hybrid search](/ai/08-hybrid-search-reranking/) · [Retrieval evaluation](/ai/10-retrieval-evaluation/) · [Streaming](/ai/14-streaming-responses/) · [Prompt caching](/ai/13-semantic-caching/)

## Architecture
```text
 ingest: walk NN-*.md → split by "## " headings (prepend title + section) → embed → chunks(id, file, heading, text, embedding, tsvector)
 query:  question → embed → pgvector top 20 + Postgres full-text top 20 → RRF → top 6
         → prompt (cached system rules) + numbered chunks + question → stream answer with [n] citations
```

## Stack & libraries
| Concern | Library |
|---|---|
| LLM | `@anthropic-ai/sdk` (model `claude-opus-5-5`; try `claude-haiku-5-5` for query rewriting) |
| Embeddings | Voyage AI API, or a local model via `@huggingface/transformers` |
| Vector + keyword search | Postgres 16 + `pgvector`, `tsvector` full-text search |
| DB client | `postgres` / `drizzle-orm` |
| Markdown parsing | `gray-matter` (frontmatter) + simple heading splitter |
| Python alternative | `anthropic`, `psycopg`, `pgvector` (run with `uv`) |

## A streaming call (shape from the official SDK docs)
```ts
import Anthropic from "@anthropic-ai/sdk";

const client = new Anthropic(); // reads ANTHROPIC_API_KEY (or an `ant auth login` profile)

const stream = client.messages.stream({
  model: "claude-opus-5-5",
  max_tokens: 64000,
  system: [{ type: "text", text: TUTOR_RULES, cache_control: { type: "ephemeral" } }], // stable prefix → cached
  messages: [{ role: "user", content: `${numberedChunks}\n\nQuestion: ${question}` }],
});

for await (const event of stream) {
  if (event.type === "content_block_delta" && event.delta.type === "text_delta") process.stdout.write(event.delta.text);
}
```

## Milestones
- [ ] Compose Postgres with pgvector; create the `chunks` table with vector and tsvector columns
- [ ] Ingest script: parse frontmatter, split by `##` headings, prepend "Topic > Section" to each chunk
- [ ] Embed chunks in batches; store embeddings; make ingestion idempotent (hash per chunk)
- [ ] Vector search, keyword search, then RRF fusion
- [ ] Prompt with numbered chunks and rules: answer only from context, cite [n], say "not in the notes" otherwise
- [ ] Stream answers in the terminal; print the cited file paths
- [ ] Golden set of 40 questions with expected topic files; measure recall@6 and MRR
- [ ] Try chunk size and k variations; record results in a table
- [ ] Verify prompt caching works (cache-read tokens in `usage` on repeat calls)
- [ ] Rewrite follow-up questions into standalone queries with a cheaper model

## Done when
Recall@6 ≥ 85% on your golden set, answers cite the right files, and repeat calls show cached input tokens.

## Stretch goals
Cross-encoder reranking · a Next.js chat UI (lab 47) · re-ingest only changed files on git commit.
