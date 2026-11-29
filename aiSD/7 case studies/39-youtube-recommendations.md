---
title: Design YouTube Recommendations
group: Case Studies
tone: project
level: Advanced
tagline: Billions of videos, two-stage deep retrieval and ranking, watch-time objectives and fresh signals.
kind: case-study
---
## Requirements
Personalised home feed and "up next" for billions of users from billions of videos; < 200 ms; adapt within minutes to what the user just watched; promote fresh uploads; optimise satisfying watch time, not clickbait.

## Architecture
```text
 user context (history, searches, location, time, device)
   → candidate generation (several sources, ~1,000 total):
       two-tower deep retrieval (user tower vs video tower, ANN over video embeddings)
       co-watch graph ("watched X then Y"), subscriptions, trending/fresh, topic exploration
   → ranking model (deep multi-task): P(click), expected watch time, P(like), P(dismiss), P(survey satisfied)
   → re-rank: diversity, freshness, policy (borderline content demoted), dedupe watched
   → serve; log impressions + outcomes (watch %, skips) → streaming features + daily training
```

## Deep dives
- **Objective**: ranking by expected watch time and satisfaction rather than clicks reduces clickbait.
- **Freshness**: new videos have no history → content features (title/thumbnail embeddings, creator stats) and exploration traffic; real-time engagement velocity boosts.
- **Real-time features**: last few watched videos via streaming pipelines into the feature store, so recommendations react within the session.
- **Scale**: precompute candidates for heavy users; embeddings updated as models retrain; ANN indexes sharded and replicated.
- **Evaluation**: offline recall/nDCG; online A/B on watch time, satisfaction surveys, retention.

## Interview questions
<details><summary>Why optimise watch time instead of CTR?</summary>

CTR rewards misleading thumbnails; expected watch time and satisfaction better reflect value to the user.

</details>
<details><summary>How do new uploads get recommended?</summary>

Content embeddings, creator signals and dedicated exploration slots provide initial exposure; early engagement then feeds the ranking model.

</details>
<details><summary>How do recommendations react to what I just watched?</summary>

Session events stream into real-time features (recent watches, embeddings), which the candidate and ranking models read on the next request.

</details>

## Takeaway
Multiple candidate sources + deep multi-task ranking on watch time and satisfaction + real-time features + exploration for fresh content.
