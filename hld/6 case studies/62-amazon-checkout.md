---
title: Design Amazon Checkout (E-commerce Orders)
group: Case Studies
tone: project
level: Advanced
tagline: Cart, inventory reservation, payment and order orchestration with sagas, idempotency and the outbox pattern.
kind: case-study
---
## Requirements
Cart, checkout, reserve inventory, take payment, create the order, notify warehouse and customer. Prime Day spikes (10× traffic). **Never oversell, never double charge**, and stay available.

## High-level design
```text
 Client ─▶ Gateway ─▶ Cart service (Redis/DynamoDB per user)
                  └─▶ Checkout / Order orchestrator (saga)
                        1. create order (PENDING)            ─▶ Orders DB
                        2. reserve inventory (with TTL)       ─▶ Inventory service (DB per warehouse/SKU)
                        3. authorize payment (idempotency key) ─▶ Payment service ─▶ PSP
                        4. confirm order (PLACED)             ─▶ outbox ─▶ Kafka: OrderPlaced
                     compensations: release inventory ← void payment ← cancel order
 Kafka consumers: fulfilment/warehouse, email, analytics, recommendations
```

## Deep dives
- **Inventory**: reserve, don't decrement blindly. `UPDATE stock SET reserved = reserved + 1 WHERE sku = ? AND available - reserved >= 1` (atomic conditional update). Reservations expire if checkout doesn't complete.
- **Payment**: authorize at checkout, **capture on shipment**. Idempotency key = order id, so retries never double charge.
- **Saga orchestration** (Temporal/Step Functions) makes the multi-step flow durable: a crash mid-checkout resumes or compensates.
- **Outbox** ensures `OrderPlaced` is published exactly when the order commits.
- **Read path** (product pages) is separate and massively cached; the write path (checkout) is protected with rate limits and queues during spikes.

## Interview questions
<details><summary>How do you prevent overselling the last item?</summary>

An atomic conditional update (or row lock) when reserving, so only one checkout can take the last unit.

</details>
<details><summary>Why authorize then capture?</summary>

Money is held but not taken until the item ships; if fulfilment fails, you void instead of refunding.

</details>
<details><summary>What happens if the service crashes after charging but before confirming?</summary>

The saga orchestrator persists state and resumes; idempotent steps can be retried safely, or compensations run.

</details>

## Takeaway
Reserve inventory atomically, authorize with idempotency, orchestrate with a durable saga, and publish events through an outbox.
