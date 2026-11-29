---
title: Dual Write Problem & the Outbox Pattern
group: Async & Events
tone: structural
level: Advanced
tagline: Saving to the database and publishing an event can't be atomic — unless you write the event into the database too.
source: Shrayansh · Dual Write Problem
---
## The problem
```text
 placeOrder():
    db.insert(order)          ✅
    kafka.publish(OrderPlaced) ✗ broker down / service crashes here
```
The order exists but no one is told → inventory never reserved, email never sent. Reverse the order and you may publish an event for an order that was never saved. Two systems, no shared transaction = **dual write**. Wrapping both in try/catch doesn't fix it — the process can die between the two lines.

## Transactional Outbox
Write the event to an **outbox table in the same database, in the same local transaction** as the business data.
```text
 BEGIN
   INSERT INTO orders (...)
   INSERT INTO outbox (id, aggregate_id, type, payload, published=false)
 COMMIT                               ← atomic: both or neither

 Relay (separate process):
   SELECT * FROM outbox WHERE published=false ORDER BY id
   publish each to Kafka → mark published (or delete)
```
If the relay crashes after publishing but before marking, it republishes → **at-least-once** delivery → consumers must be **idempotent** (dedupe by event id).

## Two ways to run the relay
| Polling publisher | Change Data Capture (CDC) |
|---|---|
| poll the outbox table every N ms | tail the DB's transaction log (Debezium reads MySQL binlog / Postgres WAL) |
| simple | near real-time, no polling load, more infrastructure |

## Related: Inbox pattern
On the consumer side, store processed event ids in an **inbox table** inside the same transaction as the side effect → duplicates are ignored.

## Interview questions
<details><summary>What is the dual write problem?</summary>

Writing to a database and a broker separately can't be atomic; a crash between them leaves them inconsistent.

</details>
<details><summary>How does the outbox pattern fix it?</summary>

The event is written to an outbox table in the same DB transaction; a relay publishes it afterwards.

</details>
<details><summary>What delivery guarantee does the outbox give?</summary>

At-least-once, so consumers must be idempotent.

</details>

## Takeaway
Never write to two systems and hope. Write once (DB + outbox atomically), then relay with at-least-once delivery and idempotent consumers.
