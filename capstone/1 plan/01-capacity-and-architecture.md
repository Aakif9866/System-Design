---
title: "Phase 1 — Capacity Estimates & High-Level Architecture"
group: Plan
tone: creational
level: Advanced
kind: phase
tagline: Size the system with back-of-envelope math, then draw the architecture and justify each component.
---
## Estimates (assumptions stated, round numbers)
- 5,000 monthly active learners, 1,000 daily; peak 100 concurrent.
- Tutor: 10 questions/learner/day → 10k/day (~0.1/s average, ~2/s peak). ~7k input tokens (system + 6 chunks + history) and ~500 output each.
- Interviews: 1 attempt/learner/week → ~700/week; grading ~10k input + 1.5k output tokens.
- Notes corpus: ~250 topics → ~3,000 chunks × 1,024-dim embeddings ≈ 12 MB. pgvector is plenty.
- **Cost check**: compute monthly tokens × current model prices for your chosen models; prompt caching of the stable system prompt and tools reduces the input side substantially. Set a per-user daily token quota from this.

## Architecture
```text
 Browser ─▶ Vercel (Next.js App Router)
             ├─ static/ISR pages: topics, roadmap (from the notes)
             ├─ route handlers: /api/tutor (SSE), /api/interviews, /api/progress, /api/search
             ├─ Auth.js (GitHub/Google OAuth) → sessions
             └─ middleware: auth, rate limiting (Upstash/Redis)
 Postgres (Neon) + pgvector: users, progress, tasks, conversations, interviews, chunks(embedding, tsvector)
 Redis: rate limits, token quotas, semantic cache (optional), BullMQ queues
 Worker (Railway/Fly): BullMQ jobs — ingest notes, embed chunks, grade interviews, nightly evals
 Anthropic API (Claude models via the SDK) · Embeddings API · OpenTelemetry → Grafana Cloud/Langfuse
```

## Why each piece (trade-offs to say out loud)
| Choice | Why | Alternative |
|---|---|---|
| Next.js on Vercel | SSR/ISR, route handlers, streaming, simple deploys | separate React SPA + Fastify API |
| Postgres + pgvector | one database for relational data, full-text and vectors at this scale | dedicated vector DB (unneeded at 3k chunks) |
| Redis + BullMQ | quotas and async jobs (grading, ingestion) | Postgres-backed queue (pg-boss) |
| Separate worker | long jobs off the request path; independent scaling | Vercel cron/functions (time limits) |
| Hosted LLM API | no GPUs to run; best quality | self-hosting (not worth it at this scale) |

## Data flows to sequence-diagram
1. Ask tutor: auth → quota check → embed query → hybrid search → prompt → stream → save message + usage.
2. Submit interview: save answer → enqueue grade job → worker grades → status update → learner sees feedback.
3. Re-ingest notes: admin trigger → job walks repo files → chunk → embed changed chunks → upsert.

## Checklist
- [ ] Write the estimates with explicit assumptions and a monthly AI cost range
- [ ] Draw the architecture diagram (boxes and arrows) and a sequence diagram for each flow
- [ ] Record each technology choice with one-line reasoning and the alternative
- [ ] Identify single points of failure and what happens when each dependency is down
- [ ] Decide per-user quotas and the degradation behaviour when exceeded

## Done when
You can explain every box, why it exists, what it costs, and what happens when it fails, in five minutes.

Related: [Back-of-envelope (HLD)](/hld/07-back-of-envelope-estimation/) · [Capacity for LLM apps](/ai/04-capacity-estimation-llm-apps/) · [RAG architecture](/ai/05-rag-architecture/)
