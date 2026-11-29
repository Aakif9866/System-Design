---
title: Release Management & Rollback
group: Delivery
tone: structural
level: Intermediate
tagline: Make every release reversible: versioning, release trains, rollback vs roll-forward, and data-safe changes.
---
## Rollback-first thinking
Before shipping, answer: **how do we undo this in under five minutes?**
| Change type | Undo mechanism |
|---|---|
| stateless code | redeploy previous image (or Argo CD revert) |
| feature behaviour | turn off the feature flag |
| config | revert the config commit |
| database schema | expand–contract migrations so old code still works; avoid destructive changes in the same release |
| data migration | keep old data until verified; backfills are idempotent and resumable |

## Rollback vs roll-forward
- **Rollback**: return to the last known good version. Fastest when the change is isolated and data-compatible.
- **Roll-forward**: ship a fix. Needed when data has already changed shape or external parties saw new behaviour. Requires a fast pipeline.

## Release practices
- **Small batches**: smaller releases are easier to debug and revert.
- **Release notes / changelog** generated from commits (Conventional Commits).
- **Release trains** (fixed cadence) for mobile apps and large organisations; continuous for web services.
- **Freeze windows** around peak events (Big Billion Days, IPL final), with an exception process.
- **Deployment markers** on dashboards so you can correlate metric changes with releases.

## Mobile and client apps
You can't roll back an installed app: use server-driven config, feature flags, staged rollouts in app stores, and minimum-version enforcement.

## Interview questions
<details><summary>When can't you simply roll back?</summary>

When the release changed data in a non-backward-compatible way, sent external side effects, or when clients (mobile apps) already updated; then you roll forward with a fix.

</details>
<details><summary>How do you make schema changes reversible?</summary>

Expand–contract: add new structures alongside old ones, migrate gradually, and only remove old structures in a later release once nothing uses them.

</details>
<details><summary>Why add deployment markers to dashboards?</summary>

To immediately see whether a metric change coincides with a release, speeding up diagnosis and rollback decisions.

</details>

## Takeaway
Design every release to be undone quickly: small batches, flags, immutable artifacts and backward-compatible data changes.
