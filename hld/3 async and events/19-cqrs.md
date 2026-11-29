---
title: CQRS — Command Query Responsibility Segregation
group: Async & Events
tone: structural
level: Advanced
tagline: Separate the write model from the read model so each can be shaped and scaled for its own job.
source: Piyush Garg · CQRS + Shrayansh · Microservices Patterns (SAGA, Strangler, CQRS)
---
## The idea in one line
**Use one model (and often one database) for writes — commands — and a different, denormalised model for reads — queries.**

## Why
In most apps reads outnumber writes 10–100×, and reads want different shapes (dashboards, search, feeds with joins across 5 tables) than writes (normalised, validated, transactional). One model serving both is a compromise for each.

```text
              ┌── Command side ──────────────────────┐
 POST /orders │ validate → Order aggregate → Write DB (normalised, Postgres)
              └──────────────┬───────────────────────┘
                             │ events: OrderPlaced, OrderShipped (Kafka / outbox)
                             ▼
              ┌── Query side ────────────────────────┐
 GET /orders  │ projector updates Read DB(s): Elasticsearch (search),
              │ Redis (user's recent orders), Cassandra (history)
              └──────────────────────────────────────┘
```

## Levels of CQRS
1. **Code-level** — separate command handlers and query handlers, same DB. Cheap, cleaner code.
2. **Separate read replicas / views** — materialised views or replicas for queries.
3. **Separate stores + events** — full CQRS; read DB updated asynchronously → **eventual consistency**.

## Benefits
- Scale reads and writes independently.
- Read models optimised per screen (no heavy joins at query time).
- Pairs naturally with **event sourcing** (events feed the projections) and microservices (a service builds its own read view of others' data instead of calling them).

## Costs
- More moving parts, duplication of data.
- **Read-your-writes lag:** user places an order and the list doesn't show it yet → return the created object from the command, or read from the write side briefly, or show "processing".

## When to use
Read/write asymmetry, complex queries over data owned by many services, high scale. **Don't** use it for simple CRUD apps.

## Interview questions
<details><summary>When is CQRS overkill?</summary>

Simple CRUD apps with similar read and write shapes and modest scale.

</details>
<details><summary>How do read models get updated?</summary>

From events emitted by the write side, usually asynchronously (outbox + Kafka).

</details>
<details><summary>How do you handle read-your-writes in CQRS?</summary>

Return the created object from the command, read from the write side briefly, or show a pending state.

</details>

## Takeaway
CQRS = "writes go here, reads come from there", connected by events. Powerful at scale, overkill for CRUD.
