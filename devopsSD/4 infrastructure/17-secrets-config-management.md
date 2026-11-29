---
title: Secrets & Configuration Management
group: Infrastructure
tone: hld
level: Intermediate
tagline: Keep credentials out of code and images: secret managers, dynamic credentials, rotation and workload identity.
---
## Rules
1. Never commit secrets (scan repos with gitleaks/trufflehog in CI and pre-commit).
2. Never bake secrets into container images.
3. Inject at runtime from a **secret manager**; grant access per service (least privilege).
4. Rotate regularly and on any suspicion of exposure; audit access.

## Options
| Tool | Notes |
|---|---|
| Cloud secret managers (AWS Secrets Manager, GCP Secret Manager, Azure Key Vault) | managed, IAM-integrated, rotation hooks |
| HashiCorp Vault / OpenBao | dynamic secrets, PKI, encryption-as-a-service |
| Kubernetes Secrets | enable encryption at rest; sync from a manager via External Secrets Operator |
| SOPS / Sealed Secrets | encrypted secrets stored in Git (GitOps-friendly) |
| Doppler, Infisical | developer-friendly secret platforms |

## Better than secrets: no long-lived secrets
- **Workload identity**: pods/functions get short-lived cloud credentials through their identity (IAM roles for service accounts, GCP workload identity). No keys to leak.
- **OIDC from CI**: GitHub Actions exchanges a short-lived token for cloud access; no stored cloud keys in CI.
- **Dynamic database credentials** (Vault): unique, expiring credentials per service instance.

## Config vs secrets
Non-sensitive config (feature toggles, URLs, timeouts) lives in ConfigMaps/env/config services and Git; secrets go to a manager. Both are versioned, and changes are rolled out like code.

## Interview questions
<details><summary>A developer committed an API key to a public repo. What do you do?</summary>

Revoke/rotate it immediately (assume it's compromised), check access logs for misuse, then remove it from history and add secret scanning to prevent recurrence.

</details>
<details><summary>Why prefer workload identity over access keys?</summary>

Credentials are short-lived and issued automatically, so there's nothing long-lived to leak or rotate manually.

</details>
<details><summary>Are Kubernetes Secrets secure by default?</summary>

They're only base64-encoded; enable etcd encryption at rest, restrict RBAC, or source them from an external secret manager.

</details>

## Takeaway
Secrets live in a manager, are injected at runtime with least privilege, are rotated and audited, and wherever possible are replaced by short-lived identity-based credentials.
