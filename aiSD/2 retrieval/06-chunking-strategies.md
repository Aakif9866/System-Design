---
title: Chunking Strategies
group: Retrieval
tone: creational
level: Intermediate
tagline: How you split documents decides what can be retrieved; size, overlap, structure and context enrichment.
---
## Why chunking matters
Retrieval returns chunks, not documents. If an answer spans two chunks, or a chunk mixes three topics, even a perfect search engine returns the wrong thing.

## Strategies
| Strategy | How | Good for |
|---|---|---|
| Fixed size + overlap | e.g. 500 tokens, 50–100 overlap | quick baseline, uniform text |
| **Structure-aware** | split on headings, paragraphs, list items, code blocks | docs, wikis, markdown (best default) |
| Recursive | try big separators (sections) then smaller ones until under the limit | mixed documents |
| Semantic | split where embedding similarity between sentences drops | long narrative text |
| Row/record | one chunk per FAQ, ticket, product, table row | structured data |

## Enrich chunks with context
A chunk like "It must be renewed every 90 days" is useless alone. Prepend context before embedding:
```text
 Document: "Security Policy 2026" > Section: "API keys"
 It must be renewed every 90 days.
```
- **Contextual retrieval**: use a cheap LLM to write a one-line summary situating each chunk in its document and prepend it before embedding/indexing.
- **Parent–child**: index small chunks for precise matching, but send the larger parent section to the LLM.

## Sizing rules of thumb
- Smaller chunks → precise matches, less context per hit. Larger → more context, diluted embeddings.
- Start structure-aware at ~300–600 tokens, test with your eval, adjust.
- Keep tables and code blocks intact.

## Interview questions
<details><summary>Why add overlap between chunks?</summary>

So sentences near a boundary appear with their neighbours, reducing answers split across chunks.

</details>
<details><summary>What is parent–child retrieval?</summary>

Match against small chunks for precision, then return their larger parent section to give the model enough context.

</details>
<details><summary>How would you chunk a 300-page PDF manual?</summary>

Parse layout (headings, tables), split by sections and sub-sections under a token limit, keep tables whole, prepend document/section titles, and evaluate retrieval on real questions.

</details>

## Takeaway
Chunk along the document's own structure, keep context with each chunk, and let your retrieval eval choose the size.
