---
title: Search Ranking (Learning to Rank)
group: ML System Design
tone: creational
level: Advanced
tagline: From BM25 to learned ranking: query understanding, retrieval, features, click models and evaluation.
---
## The search stack
```text
 query → query understanding (spell-fix, intent, entities, synonyms, embeddings)
       → retrieval: inverted index (BM25) + vector ANN → ~1,000 candidates
       → learning-to-rank model (features below) → top 50
       → re-rank: personalisation, diversity, business rules → results page
       → log impressions, clicks, dwell, add-to-cart → training data
```

## Learning to rank
- **Pointwise**: predict relevance per (query, doc).
- **Pairwise**: learn which of two docs should rank higher (RankNet, LambdaMART).
- **Listwise**: optimise the whole ranking metric (LambdaRank/nDCG).
Gradient-boosted trees (LambdaMART) remain a strong baseline; neural rankers and cross-encoders add semantic understanding.

## Features
Text match (BM25 per field, embedding similarity), document quality (popularity, ratings, freshness), query–doc behavioural stats (historical CTR), user context (location, past purchases), price/availability for e-commerce.

## Labels
Human relevance judgments (expensive, precise) + implicit feedback from clicks (abundant, biased by position: top results get clicks because they're on top). Use click models / randomisation to de-bias.

## Evaluation
Offline: nDCG@10, MRR on judged queries. Online: CTR, successful sessions, zero-result rate, time to click, conversions, via A/B tests or interleaving.

## Interview questions
<details><summary>Why can't you train only on raw clicks?</summary>

Position bias: users click top results regardless of quality, so the model would learn to keep whatever is already on top.

</details>
<details><summary>What is LambdaMART?</summary>

A gradient-boosted tree model trained with a ranking objective that directly improves metrics like nDCG; a classic, strong learning-to-rank baseline.

</details>
<details><summary>How do you measure search quality online?</summary>

A/B tests or interleaving on metrics like successful-session rate, CTR at top positions, zero-result rate and conversions.

</details>

## Takeaway
Understand the query, retrieve broadly, rank with learned models on rich features, de-bias clicks, and validate with online experiments.
