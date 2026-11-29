---
title: DevSecOps & Software Supply Chain Security
group: Security
tone: hld
level: Advanced
tagline: Shift security left into the pipeline: dependency and image scanning, SBOMs, signing, provenance and policy gates.
---
## The threat
Attackers increasingly target the **path to production**: malicious packages, compromised build systems, leaked CI credentials, tampered images. Your pipeline is part of your attack surface.

## Controls along the pipeline
```text
 code ─ secret scanning, SAST (CodeQL/Semgrep), signed commits
 deps ─ SCA: known vulns (Dependabot/Renovate, Snyk, osv-scanner), lockfiles, pinned versions, private mirrors
 build ─ isolated ephemeral runners, least-privilege CI tokens (OIDC), reproducible builds
 image ─ minimal base, vuln scan (Trivy/Grype), SBOM (Syft, CycloneDX/SPDX), sign (cosign/Sigstore)
 deploy ─ admission policy: only signed images from our registry, no root, no latest (Kyverno/OPA Gatekeeper)
 run ─ runtime detection (Falco), patching cadence, audit logs
```
- **SBOM** (software bill of materials): list of every component in an artifact, so you can answer "are we affected?" in minutes when the next big CVE drops.
- **SLSA** levels describe how trustworthy your build provenance is.
- **DAST** (dynamic scanning) against staging; pen tests periodically.

## Making it usable
Fail builds on critical, fixable issues only; automate dependency update PRs; give developers fast feedback in the PR. Security that blocks everything gets bypassed.

## Interview questions
<details><summary>What is an SBOM and why does it matter?</summary>

An inventory of all components in your software; when a new vulnerability is announced you can instantly find affected services.

</details>
<details><summary>How do you ensure only trusted images run in your cluster?</summary>

Sign images in CI (cosign) and enforce an admission policy that verifies signatures and allowed registries before Pods start.

</details>
<details><summary>Why use OIDC for CI cloud access?</summary>

CI gets short-lived credentials per run instead of storing long-lived cloud keys that can leak.

</details>

## Takeaway
Scan code, dependencies and images in CI, produce SBOMs, sign and verify artifacts, lock down CI credentials, and enforce policies at deploy time.
