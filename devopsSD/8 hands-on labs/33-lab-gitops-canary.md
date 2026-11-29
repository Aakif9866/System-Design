---
title: "Lab: GitOps with Argo CD + Canary Releases"
group: Hands-on Labs
tone: project
level: Advanced
difficulty: Advanced
stack: kind · Argo CD · Argo Rollouts · Prometheus
kind: project
tagline: Drive deployments from a Git repo and ship with automated canary analysis that rolls back bad versions on its own.
---
## What you'll build
An environment-config repo watched by Argo CD, and an Argo Rollouts canary (10% → 30% → 60% → 100%) gated by Prometheus success-rate analysis. Ship a deliberately broken version and watch it roll back.

## What you'll learn
[GitOps](/devops/08-gitops-argocd/) · [Deployment strategies](/devops/07-deployment-strategies/) · [Release & rollback](/devops/09-release-management-rollback/) · [SLOs](/devops/20-slo-error-budgets-alerting/)

## Stack & libraries
Argo CD, Argo Rollouts (+ kubectl plugin), Prometheus (kube-prometheus-stack), Kustomize, ingress-nginx (traffic splitting) or replica-weighted canary.

## Milestones
- [ ] Config repo with Kustomize base and staging/prod overlays
- [ ] Install Argo CD; create an Application pointing at the staging overlay
- [ ] Change replicas in Git; watch Argo CD sync; make a manual `kubectl edit` and see drift detected
- [ ] Replace the Deployment with an Argo Rollouts `Rollout` using canary steps
- [ ] AnalysisTemplate querying Prometheus for HTTP success rate ≥ 99%
- [ ] Release a healthy version: canary promotes automatically
- [ ] Release a version returning 20% errors: canary aborts and rolls back
- [ ] Promote between environments via PR that bumps the image tag
- [ ] Store a secret with Sealed Secrets or External Secrets

## Done when
All deploys happen through Git, healthy versions promote without human action, and a broken version is rolled back automatically within minutes.

## Stretch goals
Argo CD Image Updater · notifications to Slack · ApplicationSets generating apps for several services.
