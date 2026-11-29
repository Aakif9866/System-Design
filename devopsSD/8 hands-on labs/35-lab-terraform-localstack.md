---
title: "Lab: Infrastructure as Code with Terraform (+ LocalStack)"
group: Hands-on Labs
tone: project
level: Intermediate
difficulty: Intermediate
stack: Terraform/OpenTofu · LocalStack · tflint · Checkov
kind: project
tagline: Define buckets, queues and tables in Terraform, run them free against LocalStack, and review plans in CI.
---
## What you'll build
Terraform code for an S3 bucket (versioned, private), an SQS queue with a dead-letter queue, and a DynamoDB table, applied to LocalStack (an AWS emulator) so it costs nothing, with modules, remote-style state and policy checks.

## What you'll learn
[Terraform & IaC](/devops/15-terraform-iac/) · [Cloud architecture](/devops/16-cloud-architecture-vpc-multi-az/) · [Backups & DR](/devops/18-backups-disaster-recovery/) · [Object storage (HLD)](/hld/46-object-storage/)

## Stack & libraries
Terraform or OpenTofu, LocalStack (Docker), `tflint`, Checkov (policy scanning), `terraform-docs`.

## Milestones
- [ ] Run LocalStack in Docker; configure the AWS provider endpoints for it (file below)
- [ ] Bucket with versioning and public access blocked
- [ ] SQS queue with a DLQ and redrive policy
- [ ] DynamoDB table with point-in-time recovery enabled
- [ ] Extract a reusable `queue` module with inputs and outputs
- [ ] Separate `dev` and `prod` variable files; show the plan difference
- [ ] tflint + Checkov in CI; fail on public buckets
- [ ] Post `terraform plan` output as a PR comment in CI
- [ ] Destroy and recreate everything from code

## Done when
Infrastructure is fully reproducible from the repo, plans are reviewed in PRs, and policy checks block insecure resources.

## Stretch goals
Remote state in S3 with locking · import an existing resource · Terratest integration tests.
