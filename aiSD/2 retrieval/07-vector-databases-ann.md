---
title: Vector Databases & ANN Indexes
group: Retrieval
tone: creational
level: Advanced
tagline: Search millions of embeddings in milliseconds: flat, IVF, HNSW and product quantisation, and how to pick a store.
---
## The problem
Brute-force search compares the query with every vector: fine for 100k, too slow and costly for 100 M. **Approximate nearest neighbour (ANN)** indexes trade a little recall for huge speedups.

## Index types
| Index | Idea | Trade-off |
|---|---|---|
| **Flat** | compare with everything | exact; O(n) per query |
| **IVF** (inverted file) | cluster vectors into N cells (k-means); search only the closest few cells | fast; recall depends on cells probed (`nprobe`) |
| **HNSW** | multi-layer graph; greedy walk from coarse to fine layers toward neighbours | best recall/latency for in-memory; memory-hungry, slow to build |
| **PQ** (product quantisation) | compress vectors into short codes | 10–50× less memory; lower precision (often combined: IVF-PQ) |
| DiskANN | graph index on SSD | billion-scale on disk |

```text
 HNSW: layer 2  •───────•            (few nodes, long jumps)
       layer 1  •──•──•──•──•
       layer 0  •-•-•-•-•-•-•-•-•    (all nodes, short links) → greedy search converges on nearest neighbours
```
Tune by measuring **recall@k vs latency** on your data.

## Choosing a store
| Option | When |
|---|---|
| **pgvector** (Postgres) | you already run Postgres, < ~10–50 M vectors, want joins/filters/transactions |
| Qdrant, Weaviate, Milvus | dedicated vector DB: large scale, rich filtering, sharding |
| Pinecone, managed services | no ops, pay per usage |
| FAISS / hnswlib | library inside your service, you handle persistence |
| Elasticsearch/OpenSearch | you want keyword + vector in one engine |

## Production concerns
**Metadata filtering** (tenant, ACL, date) combined with ANN without killing recall; **multi-tenancy** (namespace per tenant or a filter); **updates/deletes** (HNSW handles deletes poorly → periodic rebuilds); **sharding + replication** like any database; **versioning** when the embedding model changes.

## Interview questions
<details><summary>HNSW vs IVF?</summary>

HNSW gives excellent recall at low latency in memory but uses more RAM and builds slowly; IVF is lighter and easy to scale, with recall controlled by how many clusters you probe.

</details>
<details><summary>Do you need a dedicated vector database?</summary>

Often not: pgvector in an existing Postgres handles millions of vectors with filters and transactions. Move to a dedicated store for very large scale or heavy filtering needs.

</details>
<details><summary>What is recall@k?</summary>

The fraction of true top-k nearest neighbours that the approximate index actually returns.

</details>

## Takeaway
Start with exact or pgvector, move to HNSW/IVF(-PQ) as you grow, and tune recall vs latency on your own queries.
