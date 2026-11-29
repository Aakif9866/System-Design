---
title: "Phase 3 — Repository & Development Environment"
group: Build
tone: creational
level: Advanced
kind: phase
tagline: Scaffold the Next.js app, database, Redis and worker so one command gives a working local stack.
---
## Repository layout
```text
 sd-tutor/
   app/                    Next.js App Router (pages, route handlers)
   src/domain/             Phase 2 domain layer (pure TS)
   src/server/             db (Drizzle schema + repositories), ai (LLM + embeddings clients), auth, rate limits
   worker/                 BullMQ worker (ingest, embed, grade, nightly evals)
   content/                git submodule or copy of lld/ hld/ aiSD/ devopsSD/ notes
   drizzle/                migrations
   evals/                  golden sets + eval runner
   compose.yaml            postgres(pgvector) + redis
   .github/workflows/      CI
```

## Stack & libraries
| Concern | Library |
|---|---|
| Framework | `next` (App Router, TypeScript strict) |
| Styling | Tailwind CSS + the Klyro tokens (CSS variables) from this site |
| DB | Postgres 16 with `pgvector`, `drizzle-orm` + `drizzle-kit`, `postgres` driver |
| Queue | `bullmq` + `ioredis` |
| Validation | `zod` (env, request bodies, LLM structured outputs) |
| Testing | `vitest`, `@playwright/test` |
| Lint/format | ESLint + Prettier (or Biome), `lint-staged` + `husky` pre-commit |
| Env | `.env.local` validated by a zod schema at startup |

## Steps
1. `npx create-next-app@latest sd-tutor --ts --app` and enable `strict` TypeScript.
2. Add `compose.yaml` with `pgvector/pgvector:pg16` and `redis:7`; `docker compose up -d`.
3. Define the Drizzle schema from Phase 2; generate and run the first migration (`CREATE EXTENSION vector`).
4. Copy the domain sketch into `src/domain` with Vitest unit tests for state transitions and graders.
5. Create `worker/index.ts` with a BullMQ worker and a health log; run it with `tsx watch`.
6. Env validation: app refuses to start if `DATABASE_URL`, `REDIS_URL`, `ANTHROPIC_API_KEY`, OAuth secrets are missing.
7. `Makefile`/npm scripts: `dev`, `db:migrate`, `db:seed`, `worker`, `test`, `e2e`.
8. Minimal CI: install, lint, type-check, unit tests on every PR.

## Checklist
- [ ] Next.js app runs with Klyro tokens and a placeholder home page
- [ ] Postgres + pgvector and Redis run via Docker Compose
- [ ] Drizzle schema and first migration applied
- [ ] Domain layer moved in with passing unit tests
- [ ] Worker process starts and connects to Redis
- [ ] Env validation with zod; `.env.example` committed (no secrets)
- [ ] Pre-commit hooks and CI running lint, types and tests

## Done when
A new contributor can clone, run `docker compose up -d && npm run db:migrate && npm run dev`, and see the app with green tests.

Related: [Twelve-factor](/devops/04-twelve-factor-apps/) · [Containers](/devops/03-containers-docker/) · [CI/CD lab](/devops/31-lab-github-actions-pipeline/)
