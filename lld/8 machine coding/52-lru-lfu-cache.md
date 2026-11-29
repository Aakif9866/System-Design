---
title: LRU & LFU Cache
group: Machine Coding
tone: project
level: Intermediate
tagline: O(1) get/put caches behind one interface, with eviction policy as a strategy.
---
## Requirements
- `get(key)` and `put(key, value)` in **O(1)**, fixed capacity.
- Eviction policy is pluggable: **LRU** (least recently used) or **LFU** (least frequently used, ties broken by recency).
- Generic key/value types.

## Data structures
```text
 LRU:  unordered_map<key, list::iterator>  +  list<(key,value)>   front = most recent
       get: splice node to front   put: insert front, evict back

 LFU:  unordered_map<key, {value, freq, iterator}>
       unordered_map<freq, list<key>>   (each list ordered by recency)
       int minFreq                      evict = back of lists[minFreq]
```

## Design
`Cache<K,V>` interface with `LruCache` and `LfuCache` implementations. A factory picks by config. The LRU HLD topic shows this used in a cache-aside read path.

## Interview questions
<details><summary>Why a doubly linked list for LRU?</summary>

It removes/moves any node in O(1) given an iterator; the hash map provides that iterator in O(1).

</details>
<details><summary>How does LFU stay O(1)?</summary>

Bucket keys by frequency and track `minFreq`. When a key's frequency rises it moves to the next bucket; minFreq only resets to 1 on insert.

</details>
<details><summary>How do you make it thread-safe?</summary>

A mutex around get/put (get also mutates order!), or shard the cache into N independently locked segments.

</details>

## Takeaway
LRU = hash map + list. LFU = hash map + frequency buckets + minFreq. Same interface, swappable policy.
