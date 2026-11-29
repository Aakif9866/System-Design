---
title: "Lab: CI/CD Pipeline with GitHub Actions"
group: Hands-on Labs
tone: project
level: Intermediate
difficulty: Intermediate
stack: GitHub Actions · Docker · Trivy · GHCR
kind: project
tagline: Lint, test, build, scan, sign and push an image on every change, with caching and OIDC instead of stored keys.
---
## What you'll build
A pipeline that runs checks on every PR and, on main, builds an image tagged with the commit SHA, scans it, pushes it to GitHub Container Registry and opens a deploy PR.

## What you'll learn
[CI/CD pipeline design](/devops/05-cicd-pipeline-design/) · [Artifacts & registries](/devops/06-build-artifacts-registries/) · [Supply chain security](/devops/24-devsecops-supply-chain/)

## Stack & libraries
GitHub Actions, `actions/setup-node` (with dependency cache), `docker/build-push-action` (with GitHub Actions layer cache), `aquasecurity/trivy-action`, `sigstore/cosign-installer`, GHCR.

## Milestones
- [ ] PR workflow: install with cache, lint, type-check, unit tests, in parallel jobs
- [ ] Integration tests against a Postgres service container
- [ ] Build the image with layer caching; tag with `${{ github.sha }}`
- [ ] Scan with Trivy; fail on critical vulnerabilities with fixes available
- [ ] Push to GHCR on main using the built-in `GITHUB_TOKEN` (no personal tokens)
- [ ] Sign the image with cosign keyless signing (OIDC)
- [ ] Generate an SBOM and attach it as an artifact
- [ ] Concurrency group to cancel outdated runs on the same branch
- [ ] Keep total PR feedback under 5 minutes

## Done when
Every PR gets fast feedback, main produces a signed, scanned, SHA-tagged image in GHCR, and no long-lived secrets are stored in the repo.

## Stretch goals
Matrix testing across Node versions · preview environment per PR · deploy step that updates a GitOps repo (lab 33).
