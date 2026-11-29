---
title: Distributed Transactions — 2PC, 3PC & Saga
group: Data & Storage
tone: creational
level: Advanced
tagline: Keep data consistent when one business action spans several databases or services.
source: Shrayansh · Handle Distributed Transactions
---
## The problem
Order placement touches **Order DB**, **Payment service** and **Inventory service**. A local ACID transaction can't span them. If payment succeeds but inventory fails, money is taken for nothing.

## Two-Phase Commit (2PC)
A **coordinator** drives all **participants**:
```text
 Phase 1 — PREPARE   coordinator → all: "can you commit?"
                     each participant: does the work, writes to log, locks rows, votes YES/NO
 Phase 2 — COMMIT    all YES → coordinator → all: COMMIT
           or ABORT  any NO / timeout → coordinator → all: ROLLBACK
```
- ✅ Atomic across nodes, strong consistency.
- ❌ **Blocking:** if the coordinator crashes after PREPARE, participants hold locks and wait (they can't decide alone).
- ❌ Slow (multiple round trips, locks held throughout) → poor fit for microservices at scale. Used inside databases (XA, Spanner with Paxos).

## Three-Phase Commit (3PC)
Adds a **PRE-COMMIT** phase between prepare and commit, plus timeouts, so participants can make progress if the coordinator dies.
- Reduces blocking, but assumes bounded network delays; still unsafe with network partitions. Rarely used in practice.

## Saga — the microservices answer
Break the transaction into a sequence of **local transactions**, each with a **compensating action** that undoes it.
```text
 CreateOrder → ReservePayment → ReserveInventory → ConfirmOrder
      ✗ inventory fails
 compensate:   RefundPayment ← CancelOrder
```
### Choreography vs Orchestration
| Choreography | Orchestration |
|---|---|
| services react to each other's **events** (Kafka) | a central **orchestrator** tells each service what to do |
| no central point, loosely coupled | flow is explicit and easy to follow |
| hard to see the overall flow, risk of cycles | orchestrator is extra component (Temporal, Camunda, AWS Step Functions) |

- ✅ No long locks, high availability.
- ❌ **Eventual consistency** — intermediate states are visible ("payment reserved, order pending"). Compensations must be **idempotent** and can't always truly undo (an email already sent).

## Choosing
Same DB → local transaction. Few DBs, strong consistency, low scale → 2PC. Microservices → **Saga** (+ outbox pattern for reliable events, idempotency for retries).

## Interview questions
<details><summary>Why is 2PC called blocking?</summary>

If the coordinator crashes after PREPARE, participants hold locks and can't decide alone until it recovers.

</details>
<details><summary>Choreography vs orchestration in Saga?</summary>

Choreography: services react to each other's events. Orchestration: a central coordinator drives steps and compensations.

</details>
<details><summary>What must compensating actions be?</summary>

Idempotent, and designed for operations that can't be truly undone (send a correction email instead of unsending).

</details>

## Takeaway
2PC = atomic but blocking. Saga = available but eventually consistent with compensations. The C++ simulates both.
