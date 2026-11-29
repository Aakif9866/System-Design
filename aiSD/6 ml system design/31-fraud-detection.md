---
title: Fraud Detection
group: ML System Design
tone: creational
level: Advanced
tagline: Score transactions in milliseconds: rules + ML, real-time features, imbalanced labels and human review.
---
## Requirements
Score every payment/sign-up/login in < 100 ms; block obvious fraud, challenge suspicious cases (OTP, 3-D Secure), allow the rest. Fraud is rare (0.1%) and adversarial (fraudsters adapt).

## Architecture
```text
 transaction → feature service (real-time aggregates) → rules engine + ML model → decision: allow / challenge / block / review
                  │                                                                  │
   streaming features (Flink/Kafka): txns per card last 10 min,                case queue → human analysts
   distinct devices per account, amount vs user's average, new beneficiary?    labels (chargebacks, confirmed fraud) → retraining
```

## Rules + ML
- **Rules** (velocity limits, blocklists, impossible travel) are explainable and instant to deploy against new attacks.
- **ML** (gradient-boosted trees, graph features) catches subtle patterns. Most systems use both: rules for hard constraints, model for scoring.
- **Graph signals**: shared devices, cards, IPs and addresses link fraud rings.

## ML specifics
- **Class imbalance**: use precision/recall, PR-AUC, cost-weighted metrics; resample or weight classes. Accuracy is meaningless (99.9% by predicting "never fraud").
- **Delayed labels**: chargebacks arrive weeks later; train on matured windows.
- **Drift**: attackers change tactics; monitor score distributions and retrain often.
- **Thresholds** set by business cost: a false positive annoys a good customer; a false negative loses money.

## Interview questions
<details><summary>Why not optimise accuracy?</summary>

With 0.1% fraud, a model that never flags fraud is 99.9% accurate and useless; use precision, recall and cost-based metrics.

</details>
<details><summary>Why keep rules if you have a model?</summary>

Rules respond instantly to new attack patterns, encode hard policy, and are explainable for compliance and disputes.

</details>
<details><summary>How do you compute "transactions in the last 10 minutes" fast?</summary>

A streaming job maintains sliding-window aggregates per card/account in a low-latency store that the scoring service reads.

</details>

## Takeaway
Real-time features + rules + ML scoring + human review, measured with cost-aware metrics and retrained against drifting adversaries.
