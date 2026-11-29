---
title: "Lab: Document Ingestion Pipeline"
group: Hands-on Labs
tone: project
level: Intermediate
difficulty: Intermediate
stack: TypeScript · BullMQ · MinIO · pgvector
kind: project
tagline: Upload PDFs and docs, parse and chunk them in workers, embed with retries, and keep the index in sync with updates and deletes.
---
## What you'll build
A production-shaped ingestion system for a RAG product: uploads go to object storage, workers parse, chunk, embed and index, with progress, retries, deduplication, re-ingestion on change and full deletion.

## What you'll learn
[RAG architecture](/ai/05-rag-architecture/) · [Chunking](/ai/06-chunking-strategies/) · [Object storage](/hld/46-object-storage/) · [Job queues (HLD)](/hld/79-project-job-queue/) · [Privacy & deletion](/ai/26-privacy-pii/)

## Architecture
```text
 upload → pre-signed PUT to MinIO → POST /documents/{id}/ingest
 queue: parse (PDF/DOCX/HTML → text + structure) → chunk → embed (batched, rate-limited) → upsert chunks
 document status: UPLOADED → PARSING → EMBEDDING → READY / FAILED (progress %)
 updates: content hash unchanged → skip; changed → re-chunk, re-embed only changed chunks
 delete: remove object, chunks, embeddings, caches (and record deletion)
```

## Stack & libraries
| Concern | Library |
|---|---|
| Queue | `bullmq` |
| Storage | MinIO + `@aws-sdk/client-s3` |
| Parsing | `unpdf` / `pdfjs-dist` for PDF, `mammoth` for DOCX, `@mozilla/readability` for HTML |
| Embeddings | Voyage AI or local model |
| Index | Postgres + `pgvector` |
| Python alternative | `unstructured` / `pymupdf` + `arq` (with `uv`) |

## Milestones
- [ ] Upload flow with pre-signed URLs and a documents table
- [ ] Parse stage for PDF and Markdown with page/heading metadata
- [ ] Structure-aware chunking with section titles prepended
- [ ] Batched embedding with rate limiting and retries; DLQ for failures
- [ ] Progress updates to the UI (SSE)
- [ ] Content hashing to skip unchanged documents and chunks
- [ ] Deletion that removes every derived artefact; test it
- [ ] Metrics: documents/hour, failure rate, embedding cost

## Done when
A 200-page PDF ingests with visible progress, re-uploading an unchanged file costs nothing, and deletion leaves no traces in the index.

## Stretch goals
OCR for scanned PDFs · contextual chunk summaries with a cheap model · per-document ACL metadata enforced at query time.
