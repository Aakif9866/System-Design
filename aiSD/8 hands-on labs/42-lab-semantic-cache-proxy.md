---
title: "Lab: Semantic Cache Proxy"
group: Hands-on Labs
tone: project
level: Intermediate
difficulty: Intermediate
stack: TypeScript · Redis · embeddings
kind: project
tagline: A proxy that returns stored answers for semantically similar questions, with scoping, thresholds and hit-quality evals.
---
## What you'll build
An HTTP proxy in front of your LLM calls: exact-match cache first, semantic cache second, model call last. Measure savings and false hits.

## What you'll learn
[Prompt & semantic caching](/ai/13-semantic-caching/) · [Embeddings](/ai/03-embeddings-and-similarity/) · [Caching strategies (HLD)](/hld/13-caching-strategies/) · [Privacy](/ai/26-privacy-pii/)

## Architecture
```text
 client → proxy: key = (tenant, locale, normalized question)
   exact hit (hash in Redis)? → return
   embed question → vector search in this tenant's cache index (threshold 0.92) → hit? → return (log similarity)
   miss → call model → store answer + embedding with TTL → return
```

## Stack & libraries
| Concern | Library |
|---|---|
| Proxy | `fastify` |
| Cache + vector index | Redis Stack (vector similarity) or Postgres + pgvector |
| Embeddings | Voyage AI or local `@huggingface/transformers` |
| LLM | `@anthropic-ai/sdk` |
| Python alternative | FastAPI + `redis` + `numpy` |

## Milestones
- [ ] Exact-match cache keyed by normalised prompt hash with TTL
- [ ] Embedding-based lookup scoped by tenant and locale
- [ ] Configurable threshold; log similarity on every hit
- [ ] Never cache personalised answers (flag per route)
- [ ] Build 100 question pairs labelled "same intent" / "different intent"
- [ ] Sweep thresholds 0.85–0.98: chart hit rate vs false-hit rate
- [ ] Dashboard: hit rate, tokens saved, estimated $ saved
- [ ] Invalidation endpoint (purge by tag when the source content changes)

## Done when
You can justify a threshold with measured false-hit and hit rates, and caching is provably scoped per tenant.

## Stretch goals
LLM judge to verify borderline hits · stale-while-revalidate for popular answers.
