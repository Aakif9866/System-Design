---
title: Unique ID Generation (Snowflake)
group: Data & Storage
tone: creational
level: Intermediate
tagline: Generate globally unique, roughly time-sorted 64-bit IDs on many machines without coordination.
---
## The problem
With sharded databases you can't use one auto-increment counter. You need IDs that are **unique across machines**, ideally **sortable by time** (great for feeds and indexes), and **compact** (64-bit fits a `BIGINT`).

## Options
| Approach | Pros | Cons |
|---|---|---|
| DB auto-increment | simple | single point of failure / bottleneck |
| UUID v4 (random 128-bit) | no coordination | big, not sortable, scattered index inserts |
| UUID v7 / ULID | time-ordered 128-bit, no coordination | 128 bits |
| Ticket server / ranges | short numbers | needs a coordinator (see URL shortener) |
| **Snowflake** (Twitter) | 64-bit, time-sorted, no coordination per ID | needs unique machine IDs and sane clocks |

## Snowflake layout (64 bits)
```text
 0 | 41 bits: ms since custom epoch | 10 bits: machine id | 12 bits: sequence
     ~69 years                         1024 machines          4096 IDs / ms / machine
```
- Each generator keeps `lastMs` and `sequence`. Same millisecond → sequence++; overflow → wait for the next ms.
- **Clock going backwards** (NTP adjustment): refuse or wait until the clock passes `lastMs`, or you'll create duplicates.

## Interview questions
<details><summary>Why are time-sorted IDs good for databases?</summary>

New rows append to the end of the B-tree index instead of random positions, reducing page splits; and sorting by ID ≈ sorting by creation time.

</details>
<details><summary>How are machine IDs assigned?</summary>

From configuration, or leased from ZooKeeper/etcd at startup so two instances never share one.

</details>
<details><summary>What breaks Snowflake?</summary>

Clock rollback and duplicate machine IDs. Guard both.

</details>

## Takeaway
Timestamp + machine + sequence packed into 64 bits gives unique, sortable IDs with no per-ID coordination.
