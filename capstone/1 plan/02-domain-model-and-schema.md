---
title: "Phase 2 — LLD: Domain Model & Database Schema"
group: Plan
tone: creational
level: Advanced
kind: phase
tagline: Design the classes, patterns and tables before coding: progress, interviews, rubrics and graders.
---
## Core entities
`User`, `Topic` (from the notes), `Progress` (topic completion + milestone ticks), `Conversation`/`Message` (tutor), `InterviewSession`, `Rubric`, `Grade`, `UsageRecord`.

## Patterns you'll apply (from the LLD track)
| Pattern | Where |
|---|---|
| **Strategy** | `Grader` interface: `LlmRubricGrader`, `KeywordGrader` (cheap fallback), swappable per question type |
| **Factory** | `QuestionFactory.create(topic)` → design question, concept quiz or code review prompt |
| **Observer** | `ProgressEvents`: topic completed → update streaks, recommend next topic, analytics |
| **State** | `InterviewSession`: `DRAFT → SUBMITTED → GRADING → GRADED / FAILED` |
| **Repository + DIP** | domain logic depends on repository interfaces; Drizzle implementations injected |
| **Template Method** | ingestion pipeline: parse → chunk → embed → upsert with per-source steps |

The TypeScript file with this phase is a compilable sketch of the domain layer: no frameworks, easy to unit-test.

## Database schema (Postgres)
```sql
users(id uuid pk, email text unique, name text, created_at timestamptz)
topic_progress(user_id uuid, topic_id text, completed_at timestamptz, primary key (user_id, topic_id))
task_progress(user_id uuid, topic_id text, task_index int, done boolean, primary key (user_id, topic_id, task_index))
conversations(id uuid pk, user_id uuid, title text, created_at timestamptz)
messages(id uuid pk, conversation_id uuid, role text, content text, citations jsonb, input_tokens int, output_tokens int, created_at timestamptz)
chunks(id text pk, topic_id text, heading text, content text, content_hash text, embedding vector(1024), tsv tsvector)
interview_sessions(id uuid pk, user_id uuid, topic_id text, question text, answer text, status text, version int, created_at timestamptz)
grades(session_id uuid pk, score int, rubric jsonb, feedback text, grader text, created_at timestamptz)
usage_records(id bigserial pk, user_id uuid, feature text, model text, input_tokens int, output_tokens int, cached_tokens int, cost_micros bigint, created_at timestamptz)
-- indexes: chunks using hnsw (embedding vector_cosine_ops); gin(tsv); messages(conversation_id, created_at)
```

## Checklist
- [ ] Class diagram of the domain (entities, interfaces, relationships)
- [ ] State diagram for InterviewSession
- [ ] Type-check the domain sketch (`npx tsc --noEmit --strict`) and add unit tests later
- [ ] Final SQL schema with primary keys, foreign keys, indexes and the `version` column for optimistic locking
- [ ] Decide which data is per-user (must be isolated and deletable)

## Done when
The domain sketch compiles, the schema supports every flow from Phase 1, and you can point to the pattern behind each extension point.

Related: [Strategy](/lld/08-strategy/) · [State](/lld/32-state/) · [SOLID part 2](/lld/06-solid-lsp-isp-dip/) · [Concurrency control](/hld/15-concurrency-control/)
