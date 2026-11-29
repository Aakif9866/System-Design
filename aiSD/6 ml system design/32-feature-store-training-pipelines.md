---
title: Feature Stores & Training Pipelines
group: ML System Design
tone: creational
level: Advanced
tagline: Compute features once, serve them consistently online and offline, and train models reproducibly.
---
## The training–serving skew problem
A data scientist computes "user's purchases last 30 days" in SQL for training; an engineer re-implements it in Java for serving. Tiny differences make the live model behave worse than in testing. **Feature stores** fix this by defining each feature once.

## Feature store architecture
```text
 feature definitions (code) ─┬─ batch pipelines (Spark/SQL) ─▶ offline store (warehouse/lake): history for training
                             └─ streaming pipelines (Flink)  ─▶ online store (Redis/DynamoDB): latest values, ms reads
 training: point-in-time correct joins of labels with features as they were at that moment (no leakage)
 serving: model server fetches online features by entity id (user_id, item_id)
```
Tools: Feast (open source), Tecton, Databricks/Vertex/SageMaker feature stores.

## Point-in-time correctness
When building training rows for an event at 10:00, use only feature values known **before** 10:00. Using later data ("label leakage") inflates offline metrics and fails in production.

## Training pipeline
Data validation → feature generation → train → evaluate against the current model on a holdout → register model with metadata (data version, code version, metrics) → deploy via canary/shadow. Orchestrated with Airflow/Dagster/Kubeflow; reproducible by versioning data and code.

## Interview questions
<details><summary>What is training–serving skew?</summary>

Features computed differently (or from different data) in training and serving, so the deployed model sees inputs unlike those it learned from.

</details>
<details><summary>What does point-in-time correctness prevent?</summary>

Label/data leakage: using information from after the prediction moment when building training examples.

</details>
<details><summary>Why both an online and offline store?</summary>

Training needs large historical data scanned cheaply; serving needs the latest values per entity in milliseconds.

</details>

## Takeaway
Define features once, materialise them offline for training and online for serving, join point-in-time, and version everything.
