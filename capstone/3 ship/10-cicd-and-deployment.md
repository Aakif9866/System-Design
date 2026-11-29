---
title: "Phase 10 — CI/CD, Deployment & Operations"
group: Ship
tone: creational
level: Advanced
kind: phase
tagline: Preview deploys per PR, migrations, production on Vercel + managed Postgres/Redis + a worker, monitoring and cost checks.
---
## Target production setup
```text
 GitHub ─▶ Actions CI: lint, types, unit, integration, e2e (mocked AI), eval smoke, build
   PR    ─▶ Vercel preview deployment + Neon database branch per PR (seeded) → Playwright against the preview URL
   main  ─▶ run Drizzle migrations (expand/contract) → Vercel production deploy
         ─▶ worker image (Docker, git SHA tag) → Railway/Fly.io deploy (rolling)
 Managed services: Neon Postgres (pgvector, branching, PITR backups), Upstash/Railway Redis, Grafana Cloud/Langfuse for telemetry
 Secrets: Vercel/Railway environment variables per environment; no secrets in the repo; OIDC where supported
```
(Kubernetes is optional here: the DevOps labs teach it, but managed platforms are the pragmatic choice at this scale. Say that trade-off in interviews.)

## Release safety
- Feature flags for the tutor and interviewer (release to yourself → 10% of users → everyone).
- Migrations are backward compatible so a rollback of the app never breaks on the new schema.
- Instant rollback: Vercel "promote previous deployment"; worker redeploy previous SHA.
- Deploy markers on dashboards; error-rate alert during the first 30 minutes after deploys.

## Cost and operations
- Monthly cost sheet: hosting, database, Redis, telemetry, AI tokens (by feature). Compare with Phase 1 estimates.
- Budgets/alerts on the AI provider account and the gateway's per-user quotas.
- Backups: database point-in-time recovery enabled; test a restore into a branch.
- On-call for yourself: alert routing to email/phone, runbooks linked.

## Checklist
- [ ] CI pipeline with all test layers and an eval smoke test
- [ ] Preview deployments with per-PR database branches and e2e against them
- [ ] Production deploy with migrations run safely before the app switches
- [ ] Worker containerised and deployed with rolling updates
- [ ] Feature flags for AI features; staged rollout plan
- [ ] Rollback rehearsed for app, worker and a migration
- [ ] Backups verified by a test restore
- [ ] Cost sheet compared with Phase 1 estimates; budget alerts configured

## Done when
Merging to main ships safely within minutes, any release can be rolled back quickly, backups restore, and you know the monthly cost per active user.

Related: [CI/CD design](/devops/05-cicd-pipeline-design/) · [Deployment strategies](/devops/07-deployment-strategies/) · [Preview environments](/devops/28-internal-developer-platform/) · [Backups & DR](/devops/18-backups-disaster-recovery/) · [FinOps](/devops/23-capacity-planning-finops/)
