---
title: Back-of-the-Envelope Estimation
group: Fundamentals
tone: concept
level: Intermediate
tagline: Quick capacity math — QPS, storage, bandwidth, servers — that turns hand-waving into a design.
source: Piyush Garg · Back of Envelope + Shrayansh · Capacity Planning of Facebook
---
## Why
"How many servers? How much storage? Do we need sharding?" Estimation gives order-of-magnitude answers in 5 minutes so your design choices are justified.

## Numbers to memorise
| Thing | Value |
|---|---|
| Seconds in a day | 86,400 ≈ **10⁵** |
| 1 million requests/day | ≈ **12 req/s** |
| 1 KB / 1 MB / 1 GB / 1 TB / 1 PB | 10³ / 10⁶ / 10⁹ / 10¹² / 10¹⁵ bytes |
| Memory read | ~100 ns |
| SSD random read | ~100 µs |
| Network round trip same DC | ~0.5 ms |
| Cross-continent round trip | ~150 ms |
| One app server (simple API) | ~1k – 10k req/s |
| Peak traffic | ≈ 2–3× average |

## The recipe
1. **DAU** (daily active users).
2. **QPS** = DAU × actions per user per day ÷ 10⁵. Peak = 2–3× QPS.
3. **Storage** = new items per day × size × retention (days) × replication factor.
4. **Bandwidth** = QPS × response size.
5. **Servers** = peak QPS ÷ QPS per server (add headroom).
6. **Cache** — 80/20 rule: cache 20% of daily read data.

## Worked example — a Facebook-like feed
- DAU = 500 M. Each user: 2 posts/day, 20 feed reads/day.
- **Write QPS** = 500M × 2 / 10⁵ = **10k/s**, peak ~30k/s.
- **Read QPS** = 500M × 20 / 10⁵ = **100k/s**, peak ~300k/s → read-heavy → replicas + cache.
- **Text storage**: 1 B posts/day × 1 KB = 1 TB/day → ×365 × 5 years ≈ **1.8 PB** (×3 replicas ≈ 5.5 PB) → must shard.
- **Media**: 10% posts have a 1 MB image → 100 M × 1 MB = 100 TB/day → object storage + CDN.
- **Cache**: 20% of daily reads' data ≈ a few TB → a Redis cluster.
- **Servers**: 300k peak / 5k per server ≈ **60 app servers** (+ headroom → ~100).

## Tips
Round aggressively (86,400 → 10⁵). State assumptions out loud. The interviewer cares about the reasoning and the conclusions (read-heavy? need sharding? CDN?), not exact numbers.

## Interview questions
<details><summary>How many requests per second is 1 million per day?</summary>

About 12 (10^6 / ~10^5 seconds in a day).

</details>
<details><summary>What do you estimate in an interview?</summary>

DAU → QPS (avg and peak), storage over time, bandwidth, cache size and number of servers.

</details>
<details><summary>Why bother with rough estimates?</summary>

They justify decisions: read-heavy → cache/replicas, petabytes → sharding/object storage.

</details>

## Takeaway
Five numbers — QPS, peak, storage, bandwidth, servers — drive almost every HLD decision.
