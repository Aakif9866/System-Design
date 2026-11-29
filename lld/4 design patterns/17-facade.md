---
title: Facade Pattern
group: Structural Patterns
tone: structural
level: Intermediate
tagline: Give a complicated subsystem one simple front door.
source: Coder Army · Lecture 17
---
## The idea in one line
**A single class with simple methods that hides a messy set of subsystem classes behind it.**

> Starting a computer: you press one power button. Behind it the PSU powers up, the BIOS runs, RAM is checked, the disk spins, the OS boots. The button is the facade.

## The problem
To place an order a client must call `Inventory.check()`, `Payment.charge()`, `Shipping.schedule()`, `Notification.send()` in the right order with the right error handling. Every client duplicates this choreography and depends on four subsystems.

## The solution
```text
 Client ──▶ OrderFacade.placeOrder(item, card)
                 │
       ┌─────────┼───────────┬──────────────┐
   Inventory   Payment    Shipping    Notification    (subsystems unchanged)
```
- The facade doesn't add new functionality — it **orchestrates** existing pieces.
- Clients can still use subsystems directly when they need fine control.

## Principle of Least Knowledge (Law of Demeter)
"Talk only to your immediate friends." A facade helps clients follow it: they know one object instead of a whole graph. Avoid chains like `order.getCustomer().getAddress().getCity()`.

## When to use
- Simplifying complex libraries (video conversion, compilers, home theatre).
- Layering an architecture (a service layer as the facade over repositories).
- In HLD, an **API Gateway** is a facade over microservices.

## Pitfalls
A facade that keeps growing becomes a "god object" — split it by use-case.

## Interview questions
<details><summary>Does a facade stop clients using the subsystem directly?</summary>

No. It's a convenience; clients needing fine control can still use subsystems.

</details>
<details><summary>What principle does Facade support?</summary>

The Principle of Least Knowledge (Law of Demeter): clients talk to one object instead of a graph of objects.

</details>
<details><summary>Where does Facade show up in HLD?</summary>

An API gateway is a facade over many microservices.

</details>

## Takeaway
Facade reduces coupling and cognitive load: one easy call instead of a recipe the client must memorise.
