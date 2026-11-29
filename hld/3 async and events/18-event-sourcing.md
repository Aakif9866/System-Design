---
title: Event Sourcing
group: Async & Events
tone: structural
level: Advanced
tagline: Store every change as an immutable event and derive current state by replaying them.
source: Piyush Garg · Event Sourcing
---
## The idea in one line
**Instead of storing the current state (balance = 700), store the full history of events (Deposited 1000, Withdrew 300) and compute state from it.**

> A bank passbook: every line is a transaction. The balance is just the sum. You never erase a line; mistakes are fixed with a new correcting entry.

## CRUD vs Event Sourcing
| CRUD | Event sourcing |
|---|---|
| `UPDATE accounts SET balance = 700` | `APPEND AccountDebited{amount: 300}` |
| history lost | complete audit trail |
| current state is the truth | the **event log** is the truth; state is derived |

## Building blocks
- **Event** — an immutable fact in past tense: `OrderPlaced`, `ItemAdded`, `OrderShipped`.
- **Event store** — append-only log per entity (stream), e.g. EventStoreDB, Kafka, or a Postgres table.
- **Aggregate** — loads its events, replays them (`apply(event)`) to rebuild state, validates new commands, emits new events.
- **Projections / read models** — consumers turn events into query-friendly views (often with CQRS).
- **Snapshots** — every N events, save the computed state so replay starts from the snapshot instead of event #1.

```text
 Command "Withdraw 300" → Aggregate (replay → balance 1000, validate) → append Withdrawn(300)
                                                                         │
                                                         publish ──▶ projections: balance view, statement view, fraud detector
```

## Benefits
Full audit log (finance, healthcare), **time travel** (state at any past moment), debugging by replay, new read models built later from history, natural fit with event-driven microservices.

## Costs
- More complex; eventual consistency between log and views.
- **Event schema evolution** — old events must still be readable (versioning/upcasting).
- Replaying long streams is slow without snapshots.
- "Delete my data" (GDPR) needs crypto-shredding or similar.

## Interview questions
<details><summary>What is the source of truth in event sourcing?</summary>

The append-only event log; current state is derived by replaying events.

</details>
<details><summary>How do you avoid replaying millions of events?</summary>

Snapshots: periodically store computed state and replay only events after it.

</details>
<details><summary>Biggest practical challenge?</summary>

Evolving event schemas while old events must remain readable, plus eventual consistency of read models.

</details>

## Takeaway
Event sourcing makes history the source of truth. Pair it with snapshots for speed and CQRS for queries.
