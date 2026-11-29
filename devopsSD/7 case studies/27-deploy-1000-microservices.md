---
title: Design Deployment for 1,000 Microservices
group: Case Studies
tone: project
level: Advanced
tagline: An internal platform where hundreds of teams ship safely many times a day: golden paths, GitOps, progressive delivery.
kind: case-study
---
## Requirements
~1,000 services, ~300 teams, thousands of deploys per day across several regions; every team self-serves; consistent security and observability; any bad deploy is caught and rolled back automatically.

## Platform architecture
```text
 developer portal (Backstage): service catalogue, owners, docs, "create service" templates (golden path)
 template → repo with Dockerfile, CI workflow, Helm chart, SLOs, dashboards, alerts pre-wired
 CI (shared reusable workflows): test → build → scan → sign → push image → PR to env config repo
 GitOps (Argo CD, one per cluster/region): sync desired state
 progressive delivery (Argo Rollouts): canary per region, automated analysis on SLO metrics → promote / rollback
 policy (Kyverno/OPA): signed images only, resource limits, labels, no privileged pods
 observability by default: OTel sidecar/agent, standard dashboards per service, error-budget tracking
```

## Key design decisions
- **Golden paths, not mandates**: the paved road is so convenient teams choose it; exceptions are possible but owned.
- **Wave rollouts**: deploy to one canary region/cluster first, then waves, so a bad change never hits every region at once.
- **Ownership metadata** in the catalogue routes alerts and incidents to the right team.
- **Change safety**: automatic rollback on SLO breach, deploy freezes during incidents, dependency-aware ordering for breaking API changes (versioned APIs, contract tests).
- **Scale of GitOps**: ApplicationSets generate Argo CD apps from the catalogue; shard controllers per cluster.

## Interview questions
<details><summary>How do you keep 300 teams consistent without slowing them down?</summary>

Golden-path templates and shared reusable pipelines that include security, observability and deployment best practices by default, with policy checks as guardrails.

</details>
<details><summary>How do you stop a bad deploy from taking down every region?</summary>

Progressive delivery in waves (canary region first) with automated SLO-based analysis and rollback before wider rollout.

</details>
<details><summary>What is an internal developer portal for?</summary>

A catalogue of services, owners, docs and templates; self-service creation of new services and visibility into health and deployments.

</details>

## Takeaway
A self-service platform: templates for new services, shared CI, GitOps per cluster, wave-based canaries with automatic rollback, policies and observability built in.
