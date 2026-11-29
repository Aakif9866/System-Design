---
title: OOP Pillars — Abstraction & Encapsulation
group: Foundations
tone: concept
level: Beginner
tagline: Hide the messy details, expose a simple interface, and protect your data from misuse.
source: Coder Army · Lecture 2
---
## Why OOP at all?
Procedural code is a list of functions working on loose data. As the program grows, any function can change any data, and nobody knows who broke what. **OOP bundles data with the functions that are allowed to touch it** — like real-world objects.

A **class** is a blueprint (the design of a car). An **object** is a real thing built from it (your car, with its own colour and fuel level).

## Abstraction — show *what*, hide *how*
> You drive a car with a steering wheel, pedals and a gear stick. You don't need to know how fuel injection works.

- The user of a class sees only a small set of public methods.
- In C++ we usually express it with a **pure virtual class** (an interface): `virtual void start() = 0;`
- Benefit: you can swap the implementation (petrol → electric) without changing the code that *uses* it.

## Encapsulation — protect the data
> A car's speedometer can be read but not set by hand. Speed changes only when you press the accelerator.

- Make data members `private`.
- Expose controlled access through methods that **validate** (`accelerate()` can't push speed below 0).
- Benefit: the object can never be in an invalid state, because the only door in has a guard.

## Abstraction vs Encapsulation (common confusion)

| Abstraction | Encapsulation |
|---|---|
| A *design* idea: hide complexity | An *implementation* idea: hide data |
| Achieved with interfaces / abstract classes | Achieved with `private` + getters/setters |
| "What does it do?" | "Who is allowed to change it?" |

## Access specifiers in C++
- `public` — anyone can use it.
- `private` — only the class itself (the default for `class`).
- `protected` — the class and its children.

## Interview tips
- Don't make every field have a public setter — that's encapsulation in name only.
- A getter that returns a non-const reference to internal data breaks encapsulation.

## Interview questions
<details><summary>Abstraction vs encapsulation?</summary>

Abstraction hides *complexity* behind a simple interface (what it does). Encapsulation hides *data* behind controlled methods (who may change it and how).

</details>
<details><summary>Why not make every field public with getters and setters?</summary>

Blind setters let callers put the object into invalid states. Expose behaviour (`withdraw()`), not raw fields, and validate inside.

</details>
<details><summary>How is an interface written in C++?</summary>

As a class with only pure virtual functions (`virtual void f() = 0;`) and a virtual destructor.

</details>

## Takeaway
**Abstraction** decides what the outside world sees; **encapsulation** guarantees the inside stays valid.
