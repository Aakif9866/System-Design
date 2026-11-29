---
title: Chain of Responsibility
group: Behavioral Patterns
tone: behavioral
level: Intermediate
tagline: Pass a request along a chain of handlers until one (or several) handles it — built as an ATM cash dispenser.
source: Coder Army · Lecture 22
---
## The idea in one line
**Link handlers in a chain; each one handles what it can and passes the rest to the next.**

> An ATM dispensing ₹3,800: the ₹2000 slot gives 1 note, passes ₹1,800 on; the ₹500 slot gives 3, passes ₹300; the ₹100 slot gives 3. Done.

## Structure
```text
 Client ──▶ Handler2000 ──next──▶ Handler500 ──next──▶ Handler100 ──next──▶ null
              <<abstract>> MoneyHandler
                + setNext(h)
                + dispense(amount)   handle part, forward remainder
```
- Each handler knows only its **next** handler.
- The client only knows the **first** handler.
- Order matters and can be reconfigured without touching handler code.

## Two flavours
1. **Pure** — exactly one handler processes the request, then stops (support tickets: L1 → L2 → manager).
2. **Pipeline** — every handler does its part (ATM notes, HTTP middleware: auth → rate limit → logging → controller).

## When to use
- Several possible handlers, and which one applies is decided at run time.
- Middleware / filters, logging levels (DEBUG → INFO → ERROR), approval workflows (leave approval by amount), event bubbling in UIs.

## Pitfalls
- A request may fall off the end unhandled — always handle the "nobody took it" case.
- Long chains are harder to debug; log which handler acted.

## Interview questions
<details><summary>What happens if no handler handles the request?</summary>

It falls off the end. Always add a default/terminal handler or report "unhandled".

</details>
<details><summary>Pure vs pipeline chain?</summary>

Pure: exactly one handler processes and stops (support escalation). Pipeline: each handler does part (ATM notes, middleware).

</details>
<details><summary>Where is Chain of Responsibility used in web frameworks?</summary>

Middleware: auth → rate limit → logging → handler.

</details>

## Takeaway
Chain of Responsibility removes a giant `if/else` of "who handles this?" and makes the order of handlers configurable.
