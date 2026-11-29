---
title: MLOps — Deploying & Monitoring Models
group: ML System Design
tone: creational
level: Intermediate
tagline: Model registry, shadow and canary releases, A/B tests, drift monitoring and retraining loops.
---
## The lifecycle
```text
 data → train → evaluate → register (versioned) → deploy (shadow → canary → full) → monitor → retrain → ...
```

## Deployment strategies for models
| Strategy | How | Why |
|---|---|---|
| **Shadow** | new model scores live traffic, results logged not used | compare safely on real data |
| **Canary** | small % of traffic uses the new model | catch issues with limited blast radius |
| **A/B test** | random split, measure business metrics | prove it's actually better |
| Interleaving (ranking) | mix results from two rankers in one list | faster, more sensitive comparisons |
| Rollback | keep previous version hot | instant recovery |

## Monitoring (beyond uptime)
- **Data drift**: input feature distributions change (new user segment, upstream bug, nulls).
- **Prediction drift**: score distribution shifts.
- **Concept drift**: the relationship between inputs and labels changes (fraudsters adapt).
- **Performance**: once labels arrive, track precision/recall/calibration by segment.
- Upstream data quality checks (schema, null rates, ranges) block bad training runs.

## For LLM apps
The same discipline applies: version prompts like code, run evals in CI, canary new prompts/models, monitor online quality signals and cost, and keep rollback one config change away.

## Interview questions
<details><summary>Shadow vs canary deployment?</summary>

Shadow runs the new model without affecting users (pure comparison); canary serves a small share of users with it to observe real impact.

</details>
<details><summary>How do you detect that a model is degrading without labels?</summary>

Monitor input and prediction distributions for drift and proxy metrics (CTR, complaint rate) until labels arrive.

</details>
<details><summary>What goes into a model registry entry?</summary>

Model artifact, version, training data and code versions, hyperparameters, evaluation metrics, and deployment status/history.

</details>

## Takeaway
Version everything, release models gradually (shadow → canary → A/B), monitor drift and outcomes, and automate retraining with quality gates.
