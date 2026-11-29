---
title: GraphRAG & Knowledge Graphs
group: Retrieval
tone: creational
level: Advanced
tagline: When answers need relationships across many documents, retrieve over entities and links, not just chunks.
---
## Where plain RAG struggles
"Which suppliers of our top three products had compliance issues last year?" needs facts scattered across contracts, product docs and audit reports, joined by relationships. Top-k similar chunks rarely contain the whole chain. Global questions ("what are the main themes across all 10,000 tickets?") also fail: no single chunk answers them.

## Knowledge graphs
```text
 (Product: Aurora) -[SUPPLIED_BY]-> (Supplier: Acme) -[HAD_ISSUE {2025}]-> (Audit: #A-17)
```
Nodes = entities, edges = typed relationships, stored in a graph DB (Neo4j, Neptune) or tables. Queries traverse multi-hop relationships precisely (Cypher/SQL).

## GraphRAG (LLM-built graphs)
1. **Extract**: an LLM reads each chunk and outputs entities and relationships (structured output).
2. **Resolve**: merge duplicates ("Acme Corp" = "ACME Ltd").
3. **Cluster** the graph into communities and **summarise** each with an LLM.
4. **Query**: local questions → find relevant entities, expand neighbours, gather their chunks; global questions → answer from community summaries (map-reduce).

## Trade-offs
| | Vector RAG | GraphRAG |
|---|---|---|
| Build cost | embeddings only | many LLM extraction calls |
| Best at | "find the passage about X" | multi-hop, relational, global "themes" questions |
| Freshness | easy incremental updates | graph maintenance and re-summarising |

Often combined: vector search finds entry points, the graph expands to related facts.

## Interview questions
<details><summary>When is GraphRAG worth its cost?</summary>

When questions are multi-hop or corpus-wide and relationships matter (compliance, investigations, research), and the corpus is stable enough to justify extraction.

</details>
<details><summary>What is entity resolution and why does it matter?</summary>

Merging different mentions of the same real-world entity; without it the graph splits facts across duplicate nodes and traversals miss connections.

</details>
<details><summary>How can you answer "main themes across all documents"?</summary>

Summarise clusters/communities offline, then map-reduce over those summaries at query time.

</details>

## Takeaway
Use graphs when the answer lives in relationships between entities; use vector RAG when it lives in a passage. Combine them for the best of both.
