---
title: DevOps Toolbox — Tools for Every Stage
group: Toolbox
tone: creational
level: Intermediate
kind: toolbox
tagline: The tools behind the labs and case studies, by stage, with sensible defaults and alternatives.
---
## By stage
| Stage | Default | Alternatives |
|---|---|---|
| Containers | Docker, Docker Compose | Podman, Buildah, BuildKit |
| CI | GitHub Actions | GitLab CI, CircleCI, Buildkite, Jenkins |
| Registry | GHCR | ECR, Artifact Registry, Harbor, Docker Hub |
| Local Kubernetes | kind | k3d, minikube, OrbStack |
| Packaging | Helm, Kustomize | Timoni, cdk8s |
| GitOps | Argo CD | Flux |
| Progressive delivery | Argo Rollouts | Flagger, Spinnaker |
| Feature flags | OpenFeature + Unleash | LaunchDarkly, Flagsmith |
| IaC | Terraform / OpenTofu | Pulumi, AWS CDK, Crossplane |
| Policy as code | Kyverno, OPA/Gatekeeper, Checkov | Conftest, tfsec |
| Secrets | External Secrets + cloud secret manager | Vault/OpenBao, SOPS, Sealed Secrets |
| Observability | OpenTelemetry + Grafana LGTM | Datadog, New Relic, Honeycomb |
| Load testing | k6 | Locust, Gatling, vegeta |
| Chaos | Chaos Mesh, Toxiproxy | LitmusChaos, Gremlin, AWS FIS |
| Supply chain | Trivy, Syft, cosign | Grype, Snyk, Dependabot/Renovate |
| Developer portal | Backstage | Port, Cortex |
| Managed platforms | Vercel (frontends), Railway / Fly.io / Render (services), Neon (Postgres) | Cloud Run, App Runner |

## Useful CLIs
`kubectl` + `k9s` (cluster), `stern` (multi-pod logs), `helm`, `argocd`, `kubectx/kubens`, `dive` (image layers), `hadolint` (Dockerfiles), `jq`/`yq` (JSON/YAML), `httpie`/`curl`, `act` (run GitHub Actions locally).

## Learning path through the labs
Compose (30) → CI pipeline (31) → Kubernetes + HPA (32) → GitOps + canary (33) → Observability + SLOs (34) → Terraform (35). Then apply all of it to the capstone's phase 10.

## Takeaway
Docker, GitHub Actions, kind, Helm, Argo CD/Rollouts, Terraform, OpenTelemetry and k6 cover nearly everything; add alternatives only when a real need appears.
