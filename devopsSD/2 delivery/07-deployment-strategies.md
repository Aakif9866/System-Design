---
title: Deployment Strategies & Feature Flags
group: Delivery
tone: structural
level: Intermediate
tagline: Rolling, blue-green and canary releases, automated analysis, and separating deploy from release with feature flags.
---
## Strategies
| Strategy | How | Pros | Cons |
|---|---|---|---|
| Recreate | stop old, start new | simple | downtime |
| **Rolling** | replace instances a few at a time | no extra capacity, no downtime | mixed versions; slow rollback |
| **Blue-green** | start full new stack (green), switch traffic at once | instant switch and rollback | double capacity during switch |
| **Canary** | send 1% → 5% → 25% → 100% to the new version, checking metrics | limits blast radius; data-driven | needs good metrics and traffic splitting |
| Shadow | copy traffic to the new version, discard responses | zero user risk | extra load; side effects must be disabled |

```viz deploy
```

## Automated canary analysis
Compare canary vs baseline on error rate, p95 latency and key business metrics; promote automatically if within thresholds, roll back automatically if not (Argo Rollouts, Flagger, Spinnaker).

## Feature flags: deploy ≠ release
Ship code dark behind a flag, then release by turning the flag on for internal users → 5% → everyone. Kill switch in seconds without a deploy.
- Use cases: progressive rollouts, A/B tests, per-tenant features, emergency disable.
- Tools: LaunchDarkly, Unleash, Flagsmith, OpenFeature (standard API), or a simple config service.
- **Hygiene**: flags are technical debt; remove them after full rollout.

## Interview questions
<details><summary>Blue-green vs canary?</summary>

Blue-green switches all traffic at once between two full environments (instant rollback, double capacity); canary shifts traffic gradually while checking metrics (smaller blast radius).

</details>
<details><summary>Why separate deployment from release?</summary>

Code can be deployed safely in an inactive state and released gradually or instantly disabled with a flag, reducing risk and decoupling engineering from launch timing.

</details>
<details><summary>What must be true for automated canary rollback to work?</summary>

Reliable, fast metrics that distinguish canary from baseline, clear thresholds, and backward-compatible changes (including data) so rolling back is safe.

</details>

## Takeaway
Use canaries with automated analysis for most services, blue-green when you need instant switches, and feature flags to decouple release from deploy.
