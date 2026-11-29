---
title: Microservices — Introduction, Decomposition & How Many
group: Microservices & Resilience
tone: behavioral
level: Intermediate
tagline: When to split a monolith, how to draw service boundaries, and how to avoid too many services.
source: Shrayansh · Microservices Patterns Part 1 + How Many Microservices
---
## Monolith vs microservices
| Monolith | Microservices |
|---|---|
| one codebase, one deployable, one DB | many small services, each deployable alone, each owns its data |
| simple to build, test, deploy at first | independent scaling, deployment and tech choice per service |
| one bug can take everything down; deploys get slow and scary as it grows | network calls, distributed data, harder debugging, ops overhead |

**Start with a (modular) monolith.** Move to microservices when team size, deploy friction or uneven scaling actually hurt.

## Principles of a good microservice
- **Single responsibility** around a business capability.
- **Loose coupling, high cohesion** — change one service without changing others.
- **Database per service** — no other service reads your tables directly; they use your API or events.
- **Independently deployable**, owned by one team (Conway's law: architecture mirrors team structure).

## Decomposition patterns
### By business capability
What the business *does*: Orders, Payments, Catalogue, Shipping, Notifications.

### By subdomain (Domain-Driven Design)
- Identify **bounded contexts** — areas where a word means one thing ("Product" in Catalogue = description + images; in Inventory = SKU + quantity).
- **Core** (your differentiator), **supporting**, **generic** (buy it: auth, email).
- One bounded context → one (or a few) services.

## How many microservices?
Too many → a **distributed monolith**: every feature touches 6 services, chatty calls, cascading failures, deploy coordination. Signals you split too much:
- services that always change and deploy together → merge them;
- a request fans out through long synchronous chains;
- a service has no data of its own;
- more services than engineers can own.

Signals to split: different scaling needs (search vs checkout), different change rates, different team ownership, different reliability needs (payments).

## Communication
**Sync** (REST/gRPC) for queries needing an immediate answer; **async** (events via Kafka) for everything that can happen later. Prefer async between services to reduce coupling.

## Interview questions
<details><summary>When should you move to microservices?</summary>

When team size, deploy friction or uneven scaling genuinely hurt; start with a modular monolith.

</details>
<details><summary>What is a distributed monolith?</summary>

Services so coupled they must change and deploy together: all the costs of microservices, none of the benefits.

</details>
<details><summary>Why database per service?</summary>

So services can change their schema and scale independently; others go through APIs or events.

</details>

## Takeaway
Split by business capability / bounded context, give each service its own data, and stop splitting when services start changing together.
