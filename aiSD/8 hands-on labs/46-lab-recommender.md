---
title: "Lab: Movie Recommender (Candidates + Ranking)"
group: Hands-on Labs
tone: project
level: Advanced
difficulty: Advanced
stack: Python (uv) · implicit · LightGBM · FastAPI
kind: project
tagline: Build the classic two-stage recommender on MovieLens: ALS candidates, a learned ranker, offline metrics and a serving API.
---
## What you'll build
Recommendations for MovieLens users: implicit-feedback ALS for candidate generation, a LightGBM ranker with user/movie/context features, offline evaluation, and a FastAPI endpoint serving top-10 in < 50 ms.

## What you'll learn
[Recommendation systems](/ai/28-recommendation-systems/) · [Feature stores](/ai/32-feature-store-training-pipelines/) · [MLOps](/ai/33-mlops/) · [Vector search](/ai/07-vector-databases-ann/)

## Architecture
```text
 MovieLens ratings → time-based split (train on past, test on future)
 candidates: ALS (implicit) top 200 + popular-in-genre top 50
 ranker: LightGBM LambdaRank on features (user genre affinity, movie popularity, recency, ALS score)
 offline: recall@200 (candidates), nDCG@10 (ranking) vs popularity baseline
 serve: FastAPI loads models + precomputed user candidates → rank → top 10
```

## Stack & libraries
| Concern | Library |
|---|---|
| Env | `uv` (`uv init`, `uv add implicit lightgbm pandas fastapi uvicorn`) |
| Candidates | `implicit` (ALS) |
| Ranking | `lightgbm` (lambdarank objective) |
| Data | `pandas` / `polars` |
| ANN (optional) | `faiss-cpu` over item factors |
| Serving | `fastapi` + `uvicorn` |

## Milestones
- [ ] Download MovieLens (100k or 1M) and do a time-based train/test split
- [ ] Popularity baseline and its nDCG@10
- [ ] ALS candidates; measure recall@200
- [ ] Feature table per (user, candidate) pair
- [ ] LightGBM ranker; compare nDCG@10 against the baseline
- [ ] Cold-start strategy for new users (popular + genre picks)
- [ ] FastAPI endpoint with precomputed candidates; measure p95 latency
- [ ] Write a model card: data, metrics, known biases

## Done when
The ranker clearly beats the popularity baseline on nDCG@10 and the API serves under 50 ms p95.

## Stretch goals
Two-tower model in PyTorch · FAISS candidate retrieval · simulated A/B test with a holdout of users.
