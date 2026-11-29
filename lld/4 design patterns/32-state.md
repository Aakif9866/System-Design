---
title: State Pattern — Vending Machine
group: Behavioral Patterns
tone: behavioral
level: Intermediate
tagline: Let an object change its behaviour when its internal state changes — each state is its own class.
source: Coder Army · Lecture 32
---
## The idea in one line
**Represent each state as a class; the object delegates to its current state, and states decide the transitions.**

> A vending machine reacts differently to "press button" depending on whether you've inserted a coin. Idle → HasCoin → Dispensing → back to Idle (or SoldOut).

## The problem
```cpp
void pressButton() {
  if (state == IDLE) cout << "Insert coin first";
  else if (state == HAS_COIN) { ... state = DISPENSING; }
  else if (state == SOLD_OUT) ...
}
```
Every method has the same giant `switch`. Adding a state means editing every method — OCP violation and a bug magnet.

## The solution
```text
 VendingMachine ◆──▶ <<interface>> State
   (context)            insertCoin(), selectItem(), dispense()
   setState(s)              ▲        ▲          ▲          ▲
                          Idle    HasCoin   Dispensing   SoldOut
```
**State diagram:**
```text
          insertCoin            select(valid)
 [Idle] ─────────────▶ [HasCoin] ─────────────▶ [Dispensing]
   ▲   ◀──── refund ────┘                             │
   └────────────────── dispensed (stock > 0) ─────────┘
                                   stock == 0 ──▶ [SoldOut]
```
- **Context** holds the current state and forwards every action to it.
- **Each state** implements only its own behaviour and calls `machine.setState(...)` to transition.

## State vs Strategy
Same UML shape! Strategy is chosen by the **client** and rarely changes; State is changed by the **states themselves** as events happen.

## When to use
Objects with clear lifecycles: vending machines, ATMs, orders (Placed → Paid → Shipped → Delivered), traffic lights, TCP connections, media players, document workflows (Draft → Review → Published).

## Interview questions
<details><summary>How do states transition in the State pattern?</summary>

Each state object handles events and calls `context.setState(next)`.

</details>
<details><summary>What bug can `setState` inside a state method cause?</summary>

The current state object may be destroyed while its method runs; don't touch members after `setState`.

</details>
<details><summary>Give three systems modelled with State.</summary>

Vending machine, order lifecycle, TCP connection, traffic light, document workflow.

</details>

## Takeaway
Replace state `switch` statements with polymorphism: each state is small, testable, and new states don't touch old ones.
