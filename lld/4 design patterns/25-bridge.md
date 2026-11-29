---
title: Bridge Pattern
group: Structural Patterns
tone: structural
level: Advanced
tagline: Split one big hierarchy into two independent ones — abstraction and implementation — joined by a reference.
source: Coder Army · Lecture 25
---
## The idea in one line
**Separate *what* something is from *how* it does its work, so both sides can vary independently.**

> A TV remote and the TV. Basic remote, advanced remote (abstraction side) × Sony, Samsung TV (implementation side). Any remote works with any TV through a common "device" interface.

## The problem — the class explosion
Cars × engines: `PetrolSedan`, `DieselSedan`, `ElectricSedan`, `PetrolSUV`, `DieselSUV`… *m* car types × *n* engines = *m×n* classes. Add one engine → add *m* classes.

## The solution
```text
   Abstraction                       Implementor
 <<abstract>> Car ◆──────────────▶ <<interface>> Engine
   # engine: Engine*                  + start()
   + drive()                              ▲      ▲       ▲
     ▲          ▲                    Petrol  Diesel  Electric
   Sedan       SUV
```
Now it's *m + n* classes. The "bridge" is the `engine` reference.

## Bridge vs Strategy (they look identical!)
The code structure is the same — composition with an interface. The difference is **intent**:
- **Strategy** — swap an *algorithm* at run time (behavioural).
- **Bridge** — design two *hierarchies* that evolve independently (structural, decided up front).

## When to use
- Two orthogonal dimensions of variation: shapes × renderers (vector/raster), notifications × channels, UI controls × platforms (Windows/Mac), devices × remotes, payment types × gateways.

## Interview questions
<details><summary>Bridge vs Strategy?</summary>

Same structure, different intent: Bridge separates two hierarchies that evolve independently (designed up front); Strategy swaps algorithms at run time.

</details>
<details><summary>What smell suggests Bridge?</summary>

Class names that multiply two dimensions (`DieselSUV`, `PetrolSedan`) causing m×n classes.

</details>
<details><summary>What does Bridge reduce m×n to?</summary>

m + n classes plus one reference between the hierarchies.

</details>

## Takeaway
When you see a class name that is two words multiplied together (`DieselSUV`), think Bridge.
