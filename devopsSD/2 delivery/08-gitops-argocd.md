---
title: GitOps with Argo CD
group: Delivery
tone: structural
level: Intermediate
tagline: Git as the source of truth for what runs: declarative manifests, pull-based sync, drift detection and audited rollbacks.
---
## The idea in one line
**GitOps stores the desired state of your environments in Git; an agent inside the cluster continuously makes reality match Git.**

```text
 app repo: code → CI builds image (sha abc123) → PR to config repo: image tag abc123
 config repo (Helm/Kustomize manifests per environment) ── watched by ──▶ Argo CD / Flux in the cluster
 agent: desired (Git) vs live (cluster) → sync differences → report Healthy / Degraded / OutOfSync
```

## Why pull-based
- CI doesn't need cluster admin credentials (the cluster pulls).
- **Drift detection**: manual `kubectl edit` changes are flagged or reverted.
- **Audit trail**: every change is a reviewed commit; rollback = `git revert`.
- Same workflow for every environment and cluster; disaster recovery = point a new cluster at the repo.

## Structuring the config repo
```text
 apps/payments/base/          (Deployment, Service, HPA)
 apps/payments/overlays/staging/  (replicas 2, staging config)
 apps/payments/overlays/prod/     (replicas 10, prod config)
```
Promotion = a PR changing the image tag in the next environment's overlay (often automated by Argo CD Image Updater or CI bots).

## Secrets in GitOps
Never commit plain secrets. Use Sealed Secrets/SOPS (encrypted in Git) or External Secrets Operator pulling from Vault/AWS Secrets Manager.

## Interview questions
<details><summary>What problem does GitOps solve?</summary>

Unclear, unaudited environment state: Git becomes the single reviewed source of truth, with continuous reconciliation and easy rollback.

</details>
<details><summary>Push vs pull deployment?</summary>

Push: CI applies changes to the cluster (needs credentials outside). Pull: an in-cluster agent fetches desired state from Git (no external admin credentials, continuous drift correction).

</details>
<details><summary>How do you handle secrets with GitOps?</summary>

Encrypt them (Sealed Secrets, SOPS) or reference an external secret manager via an operator; never store plaintext in Git.

</details>

## Takeaway
Declare environments in Git, let an in-cluster agent reconcile continuously, promote by PR, and keep secrets encrypted or external.
