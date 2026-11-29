---
title: Search & the Inverted Index (Elasticsearch)
group: Data & Storage
tone: creational
level: Intermediate
tagline: How full-text search finds and ranks documents in milliseconds, and how search engines scale out.
---
## The idea in one line
**An inverted index maps each word to the list of documents containing it, like the index at the back of a book, so a query looks up a few lists instead of scanning every document.**

## Building it
```text
 doc1: "Kafka partitions keep order"       analyse: lowercase, tokenise, remove stop words, stem
 doc2: "Redis cache keeps hot keys"         "partitions" → "partition", "keeps" → "keep"

 keep      → [doc1, doc2]
 kafka     → [doc1]
 partition → [doc1]
 cache     → [doc2]
 query "keep kafka" → intersect/union postings → rank
```

## Ranking: BM25 in words
A document scores higher when the query term appears **often in it** (term frequency, with diminishing returns), the term is **rare across all documents** (inverse document frequency), and the document is **not unusually long**. Business signals (popularity, recency) are often blended in.

## Scaling a search engine (Elasticsearch/OpenSearch)
- An index is split into **shards** (each a Lucene index) with **replicas** for availability and read throughput.
- Query → coordinator node **scatters** to shards, each returns its top-k, coordinator **gathers** and merges.
- Indexing is near-real-time (refresh ~1 s). The primary database stays the source of truth; search is fed by **CDC/events** (keep them in sync asynchronously).

## Beyond keywords
Typo tolerance (fuzzy matching), synonyms, autocomplete (prefix/edge n-grams), faceting (counts per category), and **vector/semantic search** for meaning-based matching (see the AI track: hybrid search).

## Interview questions
<details><summary>Why not use SQL LIKE '%term%'?</summary>

It can't use a normal index and scans every row; no relevance ranking, stemming or typo tolerance.

</details>
<details><summary>How do you keep the search index in sync with the database?</summary>

Publish changes (outbox/CDC) to a queue; an indexer updates Elasticsearch. Accept a second or two of lag.

</details>
<details><summary>What does IDF capture?</summary>

How rare a word is: matching "kafka" says more than matching "the".

</details>

## Takeaway
Analyse text into terms, store term → postings, rank with BM25, shard with scatter-gather, and feed it from the source of truth.
