---
title: Design a Stock Exchange (Matching Engine)
group: Case Studies
tone: project
level: Advanced
tagline: Microsecond order matching with price-time priority, a sequencer, deterministic replay and market data fan-out.
kind: case-study
---
## Requirements
Accept limit and market orders, match buyers and sellers by **price-time priority**, publish trades and order-book updates, never lose an acknowledged order, and be fair (deterministic ordering). Latency in microseconds, millions of orders per second at peaks.

## The order book (per instrument)
```text
 BIDS (buy)              ASKS (sell)
 101.0 × 300 (t1, t3)    101.5 × 200 (t2)
 100.5 × 500             102.0 × 400
 incoming SELL 400 @ 101.0 → fills 300 @ 101.0 (best bid, oldest first), 100 rests on the ask side
```
Each price level is a FIFO queue; levels sorted by price (best bid = highest, best ask = lowest).

## Architecture
```text
 brokers ─▶ gateways (auth, risk checks: limits, margin) ─▶ SEQUENCER (assigns a global sequence number)
                                                              │ append to replicated event log (durable before ack)
                                                              ▼
                                         matching engine (single thread per symbol/partition, all in memory)
                                                              │ trades + book updates (events)
                         ┌────────────────────────────────────┼─────────────────────────┐
                 market data feed (multicast/UDP)      clearing & settlement     audit/storage
```

## Why it's built this way
- **Single-threaded matching per symbol**: no locks, deterministic results, CPU-cache friendly. Parallelism comes from partitioning symbols across engines.
- **Event sourcing**: the sequenced input log is the source of truth; replaying it rebuilds the exact book (hot standby replays in lockstep and can take over instantly).
- **Everything in memory**, no database on the hot path; persistence is the append-only log.
- **Fairness**: the sequencer's order is the only order that matters.

## Interview questions
<details><summary>What is price-time priority?</summary>

Better prices match first; among orders at the same price, earlier orders match first.

</details>
<details><summary>Why single-threaded matching?</summary>

Matching must be deterministic and strictly ordered; one thread per symbol avoids locks and gives microsecond latency.

</details>
<details><summary>How do you recover a crashed matching engine?</summary>

Replay the sequenced event log (or fail over to a hot standby that has been replaying the same log).

</details>

## Takeaway
Sequencer → durable log → single-threaded in-memory matching per symbol → event fan-out. Determinism and replay are the design.
