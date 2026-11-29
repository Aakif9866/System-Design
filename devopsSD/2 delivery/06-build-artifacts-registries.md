---
title: Build Systems, Artifacts & Registries
group: Delivery
tone: structural
level: Intermediate
tagline: Reproducible builds, versioned artifacts, container registries and monorepo build caching.
---
## Artifacts
An **artifact** is the immutable output of a build: a container image, a JAR, a static site bundle, a Helm chart. Store it in a **registry/repository** with a unique version and metadata (commit, build time, SBOM, signature).

| Artifact | Registry |
|---|---|
| container images | GHCR, ECR, GCR/Artifact Registry, Docker Hub, Harbor |
| packages (npm, PyPI, Maven) | Artifactory, Nexus, GitHub Packages, CodeArtifact |
| Helm charts | OCI registries |

## Reproducible builds
Same source + same inputs → identical output. Pin base images and dependency versions (lockfiles), avoid fetching "latest" during builds, record build provenance.

## Versioning and tags
- Images: tag with the **git SHA** (immutable) plus optional semantic version (`v2.4.1`); deploy by digest for certainty.
- Libraries: semantic versioning (major.minor.patch) with changelogs.
- Retention policies clean up old artifacts but keep anything deployed recently.

## Monorepos and build speed
Tools like Turborepo, Nx, Bazel and Pants build only what changed and share a **remote cache** across CI and developers, turning 30-minute builds into 3 minutes.

## Interview questions
<details><summary>Why tag images with the git SHA?</summary>

It's immutable and traceable: you know exactly which commit is running and can roll back to any previous SHA.

</details>
<details><summary>What is a remote build cache?</summary>

A shared store of build outputs keyed by inputs; if anyone already built the same inputs, CI downloads the result instead of rebuilding.

</details>
<details><summary>Why sign artifacts?</summary>

So deploy systems can verify an image was built by your pipeline and wasn't tampered with (supply-chain security).

</details>

## Takeaway
Build reproducibly, version immutably, store in registries with provenance, and cache builds to keep pipelines fast.
