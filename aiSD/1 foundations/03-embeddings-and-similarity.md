---
title: Embeddings & Similarity
group: Foundations
tone: concept
level: Beginner
tagline: Turn text into vectors so "similar meaning" becomes "nearby points", the foundation of semantic search and RAG.
---
## The idea in one line
**An embedding model maps a piece of text (or image) to a fixed-length vector of numbers such that texts with similar meaning end up close together.**

> A city map for meaning: "car" and "automobile" live on the same street; "banana" is across town.

```text
 "How do I reset my password?"    → [0.12, -0.80, 0.33, ... 1024 numbers]
 "Forgot login credentials"        → [0.10, -0.78, 0.30, ...]   ← close
 "Best biryani in Hyderabad"       → [-0.65, 0.22, 0.91, ...]   ← far
```

## Measuring closeness
| Metric | Formula idea | Notes |
|---|---|---|
| **Cosine similarity** | angle between vectors (dot product ÷ lengths) | the default; ignores length |
| Dot product | sum of element products | equals cosine if vectors are normalised |
| Euclidean (L2) | straight-line distance | used by some ANN indexes |

Normalise vectors once at write time, then dot product = cosine and is fastest.

## What embeddings enable
Semantic search, RAG retrieval, duplicate detection, clustering/topic discovery, recommendations ("similar items"), semantic caching, classification with few examples.

## Design decisions
- **Model choice**: quality on your domain vs dimensions (cost/storage) vs latency. Hosted APIs (e.g. Voyage) or open models (sentence-transformers, BGE, E5) you run yourself.
- **Dimensions**: 384–3072 floats. 10 M chunks × 1024 dims × 4 bytes ≈ **40 GB**; quantise to int8/binary to shrink.
- **Re-embedding**: changing the model means re-embedding everything (version your index).
- **Same model for queries and documents** (or a designed pair).

## Interview questions
<details><summary>Why normalise embeddings?</summary>

Unit-length vectors make dot product equal cosine similarity, which is cheaper to compute and supported by every vector index.

</details>
<details><summary>Why not compare a query embedding with every document?</summary>

Brute force is O(n·d) per query; past a few million vectors you use approximate nearest neighbour indexes (HNSW, IVF).

</details>
<details><summary>What happens if you switch embedding models?</summary>

Old and new vectors live in different spaces; you must re-embed the corpus and swap the index atomically.

</details>

## Takeaway
Embeddings turn meaning into geometry: normalise, compare with cosine, and budget memory for dimensions × count.
