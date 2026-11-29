---
title: Infrastructure as Code with Terraform
group: Infrastructure
tone: hld
level: Intermediate
tagline: Declare cloud resources in code: plan/apply, state, modules, environments and safe collaboration.
---
## The idea in one line
**Describe infrastructure (networks, databases, clusters, DNS) in version-controlled files; a tool computes the difference from reality and applies it.**

```hcl
resource "aws_s3_bucket" "uploads" {
  bucket = "sdlab-uploads-prod"
  tags   = { team = "platform", env = "prod" }
}
```

## The workflow
```text
 edit .tf → terraform plan (shows exactly what will change) → PR review of the plan → terraform apply → state updated
```
- **State** maps your code to real resource IDs. Store it remotely (S3 + locking, Terraform Cloud) so a team doesn't corrupt it; never hand-edit it.
- **Modules** package reusable building blocks (a "service" module: ECS/K8s service + DNS + alarms).
- **Environments**: separate state per environment (directories or workspaces) and different variables; same modules.
- **Drift**: changes made in the console are detected by the next plan; ban click-ops in prod.

## Practices
Plan in CI on every PR and post it as a comment; apply only from CI after approval; pin provider versions; least-privilege CI credentials (OIDC instead of long-lived keys); policy checks (OPA/Conftest, Checkov) for security rules ("no public S3 buckets").

## Alternatives
OpenTofu (open-source Terraform fork), Pulumi (real programming languages), AWS CDK, CloudFormation, Crossplane (Kubernetes-native).

## Interview questions
<details><summary>What is Terraform state and why keep it remote?</summary>

The mapping between code and real resources; remote state with locking lets a team collaborate safely and keeps it out of laptops.

</details>
<details><summary>Why review `terraform plan` in PRs?</summary>

It shows the exact changes (including destructive replacements) before anything happens, catching mistakes like deleting a database.

</details>
<details><summary>How do you prevent insecure infrastructure?</summary>

Policy-as-code checks in CI, reusable secure modules, and blocking manual console changes.

</details>

## Takeaway
Declare infrastructure in code, review plans in PRs, keep state remote and locked, reuse modules, and enforce policies automatically.
