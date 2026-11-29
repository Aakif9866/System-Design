---
title: Introduction to System Design
group: Foundations
tone: concept
level: Beginner
tagline: What LLD and HLD are, why code structure matters, and how an interview round flows.
source: Coder Army · Lecture 1
---
## The idea in one line
**System design = deciding how the pieces of software fit together before (and while) you write them.**

> Building a house: the HLD is the city plan (roads, water, electricity — which buildings go where). The LLD is the floor plan of one building (rooms, doors, wiring). Code is the bricks.

## HLD vs LLD

| | High-Level Design (HLD) | Low-Level Design (LLD) |
|---|---|---|
| Question | *What* big components exist and how they talk? | *How* is each component built inside? |
| Talks about | Servers, databases, caches, queues, load balancers | Classes, interfaces, methods, relationships |
| Output | Architecture diagram | Class diagram + working code |
| Concerns | Scale, availability, latency, cost | Readability, extensibility, testability |
| Example | "Zomato has an Order service, a Payment service, and Kafka between them" | "`Order` has a list of `OrderItem`; `PaymentStrategy` is an interface" |

## Why LLD matters — the three pillars
Good LLD code is judged on three things:
1. **Scalability (of code)** — adding a new feature should mean *adding* a class, not rewriting ten.
2. **Maintainability** — a new teammate can find and fix a bug without breaking something else.
3. **Reusability** — logic is written once and used in many places.

Without design you get the "big ball of mud": one 2,000-line class where every change is scary.

## How an LLD interview round runs (45–60 min)
1. **Clarify requirements (5 min)** — ask what must work. "Should parking support EV charging?" List functional + non-functional requirements.
2. **Identify entities (5 min)** — nouns in the problem become classes (`ParkingLot`, `Floor`, `Spot`, `Ticket`).
3. **Relationships + UML (10 min)** — who *has* whom, who *is a* what.
4. **Apply principles & patterns (10 min)** — SOLID, Strategy for pricing, Singleton for the lot, etc.
5. **Write code (20 min)** — clean, compiling, with a small `main()` demo.

## The roadmap of this course
Foundations (OOP → UML → SOLID) → **Design patterns** (creational, structural, behavioral) → **Projects** that combine them (Google Docs, Zomato, Splitwise, Chess…). The C++ below is the "before" picture: everything in one class. You'll fix it over the next lectures.

## Interview questions
<details><summary>What is the difference between HLD and LLD?</summary>

HLD decides the big components (services, databases, caches, queues) and how they talk. LLD designs the inside of one component: classes, interfaces, relationships and code.

</details>
<details><summary>What are the first five minutes of an LLD interview for?</summary>

Clarifying requirements: list what must work (functional) and qualities like extensibility or concurrency (non-functional). Designing before agreeing on scope is the most common mistake.

</details>
<details><summary>How do you find the classes for a problem?</summary>

Underline the nouns in the requirements (ParkingLot, Spot, Ticket); they become candidate classes. Verbs (park, pay) become methods.

</details>

## Takeaway
LLD is about writing code that is **easy to change**. Every concept in this course is a tool for that one goal.
