---
title: "Phase 4 — Content Import, Topic Pages & Search"
group: Build
tone: creational
level: Advanced
kind: phase
tagline: Load the notes into Postgres, render topic pages, and add full-text search with Postgres tsvector.
---
## Goal
The app shows every topic from the notes (like this site) but from the database, with search, so later phases can link users, progress and AI to the same topic ids.

## Design
```text
 worker job "import-content": walk content/**/NN-*.md → parse frontmatter + body + sibling code file
   → upsert topics(id, track, group, title, tagline, md, code, code_lang, tasks_count, content_hash)
   → skip unchanged (content_hash) → enqueue "chunk-and-embed" for changed topics (Phase 6)
 pages: /[track] and /[track]/[slug] rendered from topics with ISR (revalidate on import)
 search: tsvector over title (weight A), tagline (B), body (C) → ts_rank → top 20 with snippets (ts_headline)
```

## Steps
1. Reuse the parsing logic from this site's `web/lib/content.ts` (frontmatter, groups, tasks count).
2. `topics` table + GIN index on a generated `tsv` column.
3. Import job (idempotent, content-hash based) and an admin-only "re-import" button.
4. Topic page: markdown rendering with Shiki highlighting, labs, task checklists (reuse components from this site).
5. `/api/search?q=` using `websearch_to_tsquery`, ranked with `ts_rank_cd`, snippets with `ts_headline`.
6. ⌘K palette calling the search API (debounced, cancels stale requests).
7. Cache topic pages (ISR) and revalidate the affected paths after import.

## Checklist
- [ ] Topics table with generated tsvector column and GIN index
- [ ] Idempotent import job with content hashes; re-running changes nothing
- [ ] Track and topic pages rendered from the database with ISR
- [ ] Full-text search API with ranking and highlighted snippets
- [ ] Command palette wired to the API with debouncing and cancellation
- [ ] Revalidation of changed pages after import
- [ ] Test: searching "consistent hashing" returns the HLD topic first

## Done when
All ~250 topics render from Postgres, search returns relevant results in < 100 ms, and re-importing only touches changed topics.

Related: [Search & inverted index](/hld/47-search-inverted-index/) · [Caching](/hld/13-caching-strategies/) · [CDN](/hld/43-cdn-deep-dive/)
