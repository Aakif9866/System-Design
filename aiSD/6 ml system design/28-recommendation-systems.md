---
title: Recommendation Systems
group: ML System Design
tone: creational
level: Advanced
tagline: Candidate generation, ranking and re-ranking: the funnel behind Netflix, Amazon and YouTube recommendations.
---
## The funnel
```text
 millions of items ─▶ CANDIDATE GENERATION (cheap, recall)  ─▶ ~1,000
                      collaborative filtering, two-tower embeddings + ANN, "popular in your city", recent views
                   ─▶ RANKING (expensive, precision)          ─▶ ~100 scored
                      gradient-boosted trees / deep model predicting P(click), P(watch 30s), P(purchase)
                   ─▶ RE-RANKING (business rules)             ─▶ top 20 shown
                      diversity, freshness, dedupe, remove already-seen, ads/sponsored slots, fairness
```

## Core techniques
- **Collaborative filtering**: users who liked X also liked Y (matrix factorisation / ALS on the user–item interaction matrix).
- **Content-based**: item features (genre, text embeddings) matched to user profiles; solves cold-start items.
- **Two-tower model**: one network embeds users, another embeds items; recommendation = nearest item vectors to the user vector (fast with ANN).
- **Ranking model**: features = user, item, context (time, device), cross features; trained on logged impressions → clicks/purchases.

## Data and serving
- Implicit feedback (views, clicks, dwell time) far outweighs explicit ratings; log impressions too (what was shown but not clicked).
- **Offline**: train daily on the warehouse; **online**: feature store serves fresh features (last 5 clicks) at low latency.
- Precompute candidates for active users; compute rankings per request (< 100 ms budget).

## Cold start
New users: popular/trending, onboarding questions, context (location, device). New items: content features, exploration slots (bandits).

## Metrics
Offline: recall@k, nDCG, AUC. Online (what matters): CTR, watch time, conversion, retention, measured with A/B tests. Beware feedback loops (only recommending what you already recommend).

## Interview questions
<details><summary>Why split candidate generation and ranking?</summary>

Scoring millions of items with a heavy model per request is impossible; a cheap high-recall stage narrows to hundreds that the precise model can score in time.

</details>
<details><summary>How do you recommend to a brand-new user?</summary>

Popularity and trending items, contextual signals, onboarding preferences, and exploration, switching to personalisation as interactions arrive.

</details>
<details><summary>Why log impressions, not just clicks?</summary>

To know what was shown and ignored (negatives) and to correct for position bias when training.

</details>

## Takeaway
Retrieve candidates cheaply, rank precisely with rich features, re-rank for business goals, and judge with online A/B metrics.
