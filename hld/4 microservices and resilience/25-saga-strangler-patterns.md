---
title: Microservices Patterns — Saga, Strangler Fig & more
group: Microservices & Resilience
tone: behavioral
level: Advanced
tagline: Migrating a monolith safely and keeping data consistent across services.
source: Shrayansh · SAGA, Strangler, CQRS
---
## Strangler Fig — migrate without a big-bang rewrite
> A strangler fig vine grows around a tree until it replaces it.

```text
 Step 1:  Clients ─▶ Proxy/Gateway ─▶ Monolith (everything)
 Step 2:  Clients ─▶ Gateway ─┬─ /payments ─▶ new Payment service
                              └─ everything else ─▶ Monolith
 Step 3:  more routes move… Monolith shrinks
 Step 4:  Monolith retired
```
- Put a **routing layer** (gateway/reverse proxy) in front of the monolith.
- Extract one capability at a time; route its traffic to the new service; keep a rollback switch.
- Data migration: new service gets its own DB; sync via CDC/events during the transition.
- Low risk, continuous value; the hard part is untangling shared tables.

## Saga — consistency across services
(Full detail in *Distributed Transactions*.) A sequence of local transactions with **compensating actions**:
- **Choreography** — services listen and react to events. Good for 2–4 steps.
- **Orchestration** — a coordinator service drives the steps and compensations. Good for complex flows.

Rules: every step and compensation must be **idempotent**; publish events reliably (**outbox**); design UI for intermediate states ("Order pending").

## CQRS (recap)
Separate write and read models; services build their own read views from other services' events instead of querying them synchronously.

## Other patterns worth naming in interviews
| Pattern | One-liner |
|---|---|
| **API Gateway** | single entry point, auth, routing, aggregation |
| **Backend for Frontend (BFF)** | a gateway per client type (mobile vs web) |
| **Database per service** | each service owns its data |
| **Shared database** (anti-pattern mostly) | quick, but couples services |
| **Sidecar** | helper process next to each service (logging, proxy) → service mesh |
| **Circuit breaker / bulkhead / retry** | fault tolerance (next topics) |
| **Event sourcing** | store events, not state |

## Interview questions
<details><summary>How does the Strangler Fig pattern work?</summary>

Put a routing layer in front of the monolith and move one capability at a time to new services until the monolith can be retired.

</details>
<details><summary>Why is Saga needed in microservices?</summary>

Each service owns its database, so cross-service transactions use sequences of local transactions with compensations.

</details>
<details><summary>What is a BFF?</summary>

Backend for Frontend: a dedicated gateway per client type (mobile, web) shaping APIs for that client.

</details>

## Takeaway
Strangler Fig gets you *to* microservices safely; Saga keeps them consistent once you're there.
