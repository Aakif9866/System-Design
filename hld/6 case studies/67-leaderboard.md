---
title: Design a Real-Time Leaderboard
group: Case Studies
tone: project
level: Intermediate
tagline: Millions of players, live scores, "my rank" and "top 10" in milliseconds with Redis sorted sets.
kind: case-study
---
## Requirements
Games submit score updates; show global top 100, a player's rank and the players around them, plus daily/weekly boards. 10 M players, thousands of updates per second, reads in < 50 ms.

## Why a database query is too slow
`SELECT COUNT(*) FROM scores WHERE score > :mine` scans a huge range on every rank request; ORDER BY with offsets is just as bad at this scale.

## Redis sorted set (ZSET)
A skip list + hash map: O(log n) updates and rank lookups.
```text
 ZINCRBY lb:global 50 player:42          update score
 ZREVRANGE lb:global 0 99 WITHSCORES      top 100
 ZREVRANK lb:global player:42             my rank (0-based)
 ZREVRANGE lb:global r-5 r+5              players around me
```
- **Time-boxed boards**: `lb:daily:2026-11-29`, `lb:weekly:2026-W48` with TTLs; write to all relevant keys per update.
- **Ties**: encode tie-breakers in the score (e.g. `score * 10^10 + (MAX_TS - timestamp)` so earlier achievers rank higher).

## Architecture
```text
 game servers ─▶ score API (validate, anti-cheat) ─▶ Kafka ─▶ leaderboard workers ─▶ Redis ZSETs (replicated)
                                                         └─▶ durable store (Postgres/Cassandra) for history & rebuilds
 clients ─▶ leaderboard API ─▶ Redis (top-N cached for a few seconds)
```
- **Scaling beyond one Redis**: shard players by id into N sorted sets; top-K = merge each shard's top-K; global rank = sum of counts above the score in each shard (or approximate with score buckets).
- **Durability**: Redis is the serving index; the database is the source of truth for rebuilds.

## Interview questions
<details><summary>Why are sorted sets fast for rank queries?</summary>

They're backed by a skip list giving O(log n) insert, update and rank operations.

</details>
<details><summary>How do you handle weekly leaderboards?</summary>

Separate keys per period with expiry; each score update writes to the global and current-period keys.

</details>
<details><summary>How would you shard a leaderboard?</summary>

Split players across several sorted sets; merge per-shard top-K for the global top, and sum counts above a score for rank.

</details>

## Takeaway
Redis sorted sets for O(log n) ranks, period keys with TTL, Kafka in front for spikes, and a durable store behind for rebuilds.
