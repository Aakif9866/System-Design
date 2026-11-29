---
title: CI/CD Pipeline Design
group: Delivery
tone: structural
level: Intermediate
tagline: From commit to production safely: stages, fast feedback, artifacts built once, environments and gates.
---
## CI vs CD
- **Continuous Integration**: every commit is built and tested automatically; main is always releasable.
- **Continuous Delivery**: every passing build *can* be deployed with one click. **Continuous Deployment**: it *is* deployed automatically.

## A reference pipeline
```text
 PR opened ─▶ lint + type-check + unit tests (≤ 5 min) ─▶ build image (tag = git SHA) ─▶ security scans (deps, image, secrets)
           ─▶ integration tests (Testcontainers) ─▶ preview environment ─▶ review + merge
 merge to main ─▶ same image promoted ─▶ deploy staging ─▶ smoke + e2e tests ─▶ deploy prod (canary) ─▶ automated checks ─▶ 100%
```

## Design principles
- **Fast feedback**: run cheap checks first; parallelise; cache dependencies and Docker layers. Slow pipelines cause big batches and risky releases.
- **Build once, promote everywhere**: the exact image tested in staging goes to prod; only config changes.
- **Trunk-based development** with short-lived branches and feature flags beats long-lived branches.
- **Everything as code**: pipeline definitions in the repo, reviewed like code.
- **Gates**: automated (tests, scans, SLO checks during canary); manual approval only where regulation requires.
- **Database migrations**: backward-compatible (expand → migrate → contract) so old and new versions can run together.

## Interview questions
<details><summary>Why build the artifact once and promote it?</summary>

So production runs exactly what was tested; rebuilding per environment risks different dependencies and "it passed in staging" surprises.

</details>
<details><summary>How do you keep CI fast as the codebase grows?</summary>

Run only affected tests (monorepo tooling), parallelise, cache dependencies and build layers, and move slow suites after merge.

</details>
<details><summary>How do you deploy a database schema change safely?</summary>

Expand–contract: add new columns/tables compatibly, deploy code that writes both, backfill, switch reads, then remove the old schema later.

</details>

## Takeaway
Fast checks first, one immutable artifact promoted through environments, progressive production rollout, and backward-compatible migrations.
