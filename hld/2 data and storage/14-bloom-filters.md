---
title: Bloom Filters
group: Data & Storage
tone: creational
level: Intermediate
tagline: A tiny probabilistic set that says "definitely not" or "probably yes" — and saves huge numbers of lookups.
source: Piyush Garg · Bloom Filters
---
## The idea in one line
**A bit array + k hash functions that can tell you, using very little memory, that an item is *definitely not* in a set, or *probably* is.**

## How it works
```text
 bits: [0 0 0 0 0 0 0 0 0 0 0 0]      m = 12 bits, k = 3 hash functions

 add("aditya"): h1=2, h2=5, h3=9  →  [0 0 1 0 0 1 0 0 0 1 0 0]
 add("riya"):   h1=5, h2=7, h3=11 →  [0 0 1 0 0 1 0 1 0 1 0 1]

 check("kabir"): h1=2, h2=7, h3=10 → bit 10 is 0 → DEFINITELY NOT present
 check("zoya"):  h1=2, h2=7, h3=11 → all 1       → "probably present" (false positive!)
```
- **No false negatives:** if it says "no", it's truly no.
- **False positives possible:** bits may have been set by other items.
- **Can't delete** (clearing a bit could remove other items) → use a **counting Bloom filter** if needed.

```viz bloom
```

## Sizing
For *n* items and target false-positive rate *p*:
- bits **m = −n · ln(p) / (ln 2)²**
- hashes **k = (m/n) · ln 2**

1 million items at 1% FP ≈ **9.6 bits per item ≈ 1.2 MB** with k = 7. Storing the actual strings could take 50+ MB.

## Where it's used
- **Username availability** — "is this taken?" without hitting the DB for most checks.
- **Databases** (Cassandra, HBase, RocksDB) — skip SSTables that definitely don't contain a key.
- **Cache penetration** — reject lookups for keys that don't exist.
- **Web crawlers** — "have I visited this URL?"
- **Recommendations** — don't show already-seen items (Medium, Quora).
- **Malicious URL checks** in browsers.

## Interview questions
<details><summary>Can a Bloom filter give false negatives?</summary>

No. A 'no' is always correct; only 'maybe yes' can be wrong.

</details>
<details><summary>How do you delete from a Bloom filter?</summary>

You can't with the basic version; use a counting Bloom filter.

</details>
<details><summary>Where do databases use Bloom filters?</summary>

LSM-tree stores (Cassandra, RocksDB) skip SSTables that definitely don't contain a key.

</details>

## Takeaway
When a "no" answer is common and memory matters, a Bloom filter answers it in O(k) with a few bits per item.
