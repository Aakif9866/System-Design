---
title: Caching & Distributed Cache Strategies
group: Data & Storage
tone: creational
level: Intermediate
tagline: Cache-aside, read/write-through, write-back, eviction (LRU), invalidation and CDNs.
source: Shrayansh · Distributed Cache + Piyush Garg · Crash Course
---
## Why cache
Memory reads ~100 ns vs DB query ~1–10 ms. Most traffic hits a small set of hot data (80/20). A cache cuts latency and DB load massively.

## Where caches live
Browser → **CDN** (static/media at the edge) → load balancer / reverse proxy → **application cache** (in-process) → **distributed cache** (Redis / Memcached cluster) → DB's own buffer pool.

## Read strategies
**Cache-aside (lazy loading)** — the most common
```text
 read(k): v = cache.get(k)
          if miss: v = db.read(k); cache.set(k, v, ttl)
          return v
```
Only requested data is cached; cache failure isn't fatal. First request is slow; data can be stale until TTL.

**Read-through** — the cache itself loads from the DB on a miss (app talks only to the cache).

## Write strategies
| Strategy | How | Pros | Cons |
|---|---|---|---|
| **Write-through** | write cache **and** DB synchronously | cache always fresh | slower writes |
| **Write-around** | write DB only, cache fills on read | no cache pollution | first read misses |
| **Write-back (write-behind)** | write cache, flush to DB later in batches | very fast writes | data loss if cache dies before flush |

Common combo: **cache-aside reads + on write, update DB then delete the cache key** (delete, don't update, to avoid races).

## Eviction policies
**LRU** (least recently used — most common), **LFU** (least frequently used), **FIFO**, **TTL** expiry. LRU = hash map + doubly linked list → O(1) get/put (see C++).

```viz lru
```

## Hard problems
- **Invalidation** — "two hard things in CS". Use TTLs + explicit deletes on writes.
- **Thundering herd / cache stampede** — a hot key expires and 10k requests hit the DB. Fix: request coalescing (single-flight lock), staggered/jittered TTLs, refresh-ahead.
- **Hot keys** — one key gets enormous traffic → replicate it, local in-process cache.
- **Cache penetration** — requests for keys that don't exist always miss → cache negative results or use a **Bloom filter**.
- **Consistency** — cache and DB can diverge; decide how stale is acceptable.

## Distributed cache
Redis Cluster partitions keys across nodes (hash slots) with replicas; clients route with consistent hashing.

## Interview questions
<details><summary>Cache-aside vs write-through?</summary>

Cache-aside loads on a miss and the app manages the cache; write-through writes to cache and DB together, keeping the cache fresh at the cost of write latency.

</details>
<details><summary>Why delete instead of update the cache on writes?</summary>

Concurrent updates can leave a stale value in the cache; deleting forces the next read to load the current value.

</details>
<details><summary>What is a cache stampede?</summary>

A hot key expires and many requests hit the DB at once. Fix with single-flight loading, jittered TTLs or refresh-ahead.

</details>

## Takeaway
Cache-aside + TTL + delete-on-write + LRU covers most interviews. Always mention invalidation and stampede.
