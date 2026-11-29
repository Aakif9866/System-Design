---
title: Design Search Autocomplete (Typeahead)
group: Case Studies
tone: project
level: Advanced
tagline: Top suggestions for every keystroke in under 100 ms: tries with cached top-k, offline aggregation, and edge caching.
kind: case-study
---
## Requirements
As the user types "sys", show the top 5–10 completions ranked by popularity (and freshness), within ~100 ms. Billions of queries per day; suggestions can be minutes to hours stale.

## Key idea: precompute top-k per prefix
Ranking at request time is too slow. Build a **trie** where each node stores the **top-k completions** for that prefix. A lookup is then O(length of prefix).
```text
 root ─ s ─ y ─ s ─ (top: "system design", "systemd", "sys admin")
                  └ t ─ e ─ m ...
```

## Architecture
```text
 Search logs ─▶ Kafka ─▶ aggregation (batch hourly / streaming with decay) ─▶ query → count
                                     ─▶ trie builder ─▶ serialized trie shards ─▶ Suggest servers (in memory)
 Client (debounce 100–150 ms) ─▶ CDN/edge cache (popular prefixes) ─▶ Suggest service ─▶ trie shard by prefix range
```
- **Sharding** by first characters (with splits for heavy prefixes like "a" or "s").
- **Caching**: short prefixes are extremely repetitive → cache responses at the CDN/browser for minutes.
- **Freshness**: trending queries via a streaming layer with time decay, merged with the batch trie.
- **Filtering**: remove offensive/blocked terms before building; personalisation (recent searches) merged client-side or at the edge.

## Interview questions
<details><summary>Why store top-k at each trie node?</summary>

So a request doesn't traverse the whole subtree and sort; it reads a precomputed list in O(prefix length).

</details>
<details><summary>How do you keep suggestions fresh?</summary>

Rebuild the trie periodically from aggregated logs and blend in a streaming "trending" layer with time-decayed counts.

</details>
<details><summary>How do you reduce request volume?</summary>

Client debouncing, browser caching, CDN caching of popular prefixes, and only querying after 1–2 characters.

</details>

## Takeaway
Aggregate logs offline, build tries with top-k per node, serve from memory shards, and cache popular prefixes at the edge.
