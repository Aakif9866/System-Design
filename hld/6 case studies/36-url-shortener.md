---
title: Design a URL Shortener (TinyURL / bit.ly)
group: Case Studies
tone: project
level: Intermediate
tagline: The classic first HLD interview — estimation, ID generation, base62, caching and redirects.
source: Shrayansh · Design URL Shortening Service
---
## 1. Requirements
**Functional:** shorten a long URL → `sho.rt/aZ3kQ9b`; redirect short → long; optional custom alias and expiry; click analytics.
**Non-functional:** very low redirect latency, highly available, short codes not guessable in sequence (nice to have), read-heavy (100:1).

## 2. Estimation
- 100 M new URLs/month → ~**40 writes/s**; reads 100× → **~4,000 redirects/s** (peak ~10k).
- 5 years: 100M × 12 × 5 = **6 B URLs** × ~500 bytes ≈ **3 TB**.
- Code length: base62 (a–z A–Z 0–9). 62⁷ ≈ **3.5 trillion** → **7 characters** is plenty.

## 3. API
```text
 POST /api/v1/urls   {longUrl, customAlias?, expiresAt?}  → 201 {shortUrl}
 GET  /{code}        → 301/302 Location: longUrl
```
**301 (permanent)** is cached by browsers → less load but you lose analytics. **302 (temporary)** → every click hits you → analytics. Most shorteners use 302.

## 4. High-level design
```text
 Client ─▶ LB ─▶ App servers ─┬─▶ Cache (Redis): code → longUrl   (hot 20%)
                              ├─▶ DB: urls(code PK, long_url, user_id, created, expires)
                              ├─▶ ID generator (counter ranges / Snowflake)
                              └─▶ Kafka ─▶ analytics workers (click counts, geo)
```

## 5. Generating the short code (the core deep-dive)
| Approach | How | Issues |
|---|---|---|
| Hash + truncate | `base62(md5(longUrl))[:7]` | collisions → check DB & retry with salt |
| **Counter + base62** | unique integer id → base62 encode | needs a distributed unique counter |
| Pre-generated key service | offline generate random codes, hand them out | extra service, but fast & non-sequential |

**Distributed counter:** a coordinator (ZooKeeper/DB) hands each app server a **range** (server A: 1–1,000,000, server B: 1,000,001–2,000,000). Servers generate ids locally from their range → no per-request coordination, no collisions. A crashed server just wastes the rest of its range. Shuffle bits / add a salt if you don't want sequential-looking codes.

## 6. Database
Simple key-value access by `code` → a NoSQL store (DynamoDB/Cassandra) scales easily; Postgres works too with sharding by `code`. Custom alias → unique constraint.

## 7. Scaling & extras
- Cache with LRU; read-through on miss.
- Expired URLs: lazy deletion on access + periodic cleanup job.
- Rate-limit creation per user/IP (abuse, spam).
- Analytics asynchronously via Kafka so redirects stay fast.

## Interview questions
<details><summary>How do you generate unique short codes without collisions?</summary>

Give each server a range of counter IDs from a coordinator and base62-encode them.

</details>
<details><summary>301 or 302 for redirects?</summary>

302 if you want analytics (every click reaches you); 301 is cached by browsers and reduces load.

</details>
<details><summary>How do you keep redirects fast?</summary>

Cache hot codes in Redis/in-memory and record analytics asynchronously.

</details>

## Takeaway
Counter ranges + base62 for codes, cache for redirects, 302 for analytics, async click tracking.
