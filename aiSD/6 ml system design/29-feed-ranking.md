---
title: Feed Ranking (News Feed ML)
group: ML System Design
tone: creational
level: Advanced
tagline: Order thousands of eligible posts by predicted value: multi-objective scoring, features, freshness and integrity.
---
## Problem
A user has 2,000 new eligible posts (friends, pages, groups, suggested). Show them in the order that maximises long-term value: engagement users actually want, not just clicks.

## Pipeline
```text
 inventory (fan-out caches + candidate sources) → light ranker (prune to ~500)
 → heavy ranker: predict P(like), P(comment), P(share), P(hide), P(dwell > 10s), P(report)
 → value score = Σ wᵢ · P(eventᵢ)   (negative weights for hide/report)
 → re-rank: diversity (not 5 posts from one page), freshness, integrity demotions, ads insertion
 → serve; log impressions and outcomes → training data
```

## Features
User (interests, past interactions with author), post (type, age, text/image embeddings, early engagement velocity), author (relationship strength), context (time, device, network speed).

## Key considerations
- **Multi-objective**: pure click optimisation promotes clickbait; balance with satisfaction signals (surveys, hides) and integrity.
- **Freshness vs relevance**: decay old posts; boost breaking content via engagement velocity.
- **Latency**: ranking 500 posts with a deep model in < 200 ms → GPU/CPU inference servers, feature caching.
- **Position bias**: items at the top get clicked more regardless of quality; correct in training.
- Experiments: A/B test weight changes; watch long-term metrics (retention), not just next-day engagement.

## Interview questions
<details><summary>Why combine several predicted probabilities instead of one?</summary>

Different actions carry different value (a share > a like; a hide is negative); a weighted sum encodes product goals and lets you tune trade-offs.

</details>
<details><summary>How do you avoid a feed full of clickbait?</summary>

Include negative and satisfaction signals (hides, reports, surveys, dwell time), integrity classifiers that demote, and judge experiments on long-term metrics.

</details>
<details><summary>What does a light ranker do?</summary>

A cheap model that prunes thousands of candidates to a few hundred so the expensive ranker fits the latency budget.

</details>

## Takeaway
Score posts with a weighted mix of predicted outcomes, re-rank for diversity and integrity, and optimise for long-term satisfaction.
