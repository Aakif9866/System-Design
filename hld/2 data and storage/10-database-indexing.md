---
title: Database Indexing
group: Data & Storage
tone: creational
level: Intermediate
tagline: How B+ trees turn a full-table scan into a few page reads — and what indexes cost you.
source: Shrayansh · Database Indexing
---
## The idea in one line
**An index is a separate sorted data structure that maps column values to row locations, so lookups don't scan every row.**

> A book's index: to find "Kafka" you don't read 600 pages, you jump to "K", find the page numbers, go there.

## How data is stored
Rows live in fixed-size **pages** (e.g. 8 KB) on disk. Without an index, `WHERE email = 'x'` reads **every page** — O(n) disk I/O.

## B+ tree — the default index
```text
                 [ 40 | 80 ]                     ← root (in memory)
          ┌──────────┼──────────┐
     [10|20|30]  [50|60|70]  [90|100]            ← internal nodes: keys only
       │ ...                                     
   leaf pages: (key → row pointer) linked left ↔ right   ← range scans walk the leaves
```
- Very wide nodes (hundreds of keys) → height of 3–4 even for **billions** of rows → ~3–4 page reads per lookup.
- Leaves are linked → `BETWEEN`, `ORDER BY`, `>` are efficient.

## Kinds of indexes
| Index | What |
|---|---|
| **Clustered** (primary) | table rows are physically stored in index order; one per table |
| **Non-clustered** (secondary) | separate structure pointing to rows/primary key |
| **Composite** | on `(a, b, c)` — usable for `a`, `a,b`, `a,b,c` (leftmost prefix rule), not `b` alone |
| **Covering** | index contains all queried columns → no table lookup |
| **Hash** | O(1) equality, no range queries |
| **Unique** | enforces uniqueness |

## The cost
- Every **write** must update every index → slower inserts/updates.
- Extra **storage**.
- Low-cardinality columns (gender, boolean) rarely benefit.

## Rules of thumb
Index columns used in `WHERE`, `JOIN`, `ORDER BY` of frequent queries; check with `EXPLAIN`; avoid wrapping indexed columns in functions (`WHERE LOWER(email)=...` skips the index unless you index the expression).

## Interview questions
<details><summary>Why are B+ trees used for indexes?</summary>

Wide nodes keep the tree shallow (3–4 levels for billions of rows) and linked leaves make range scans efficient.

</details>
<details><summary>What is the cost of an index?</summary>

Extra storage and slower writes, since every insert/update must maintain each index.

</details>
<details><summary>What is the leftmost-prefix rule?</summary>

A composite index on (a, b, c) helps queries filtering on a, (a, b) or (a, b, c), but not on b alone.

</details>

## Takeaway
Indexes trade write speed and space for read speed. The C++ shows the core trick: a sorted index + binary search vs a full scan.
