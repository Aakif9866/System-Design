---
title: Decorator Pattern
group: Structural Patterns
tone: structural
level: Intermediate
tagline: Add responsibilities to an object at run time by wrapping it in layers — no subclass explosion.
source: Coder Army · Lecture 13
---
## The idea in one line
**Wrap an object inside another object of the same interface that adds behaviour before/after delegating.**

> Super Mario: Mario eats a mushroom → bigger. Then a star → invincible. Then a flower → shoots fire. Each power-up *wraps* the current Mario and adds an ability. You don't have a class called `BigInvincibleFireMario`.

## The problem
Pizza with toppings via inheritance: `CheesePizza`, `CheeseOlivePizza`, `CheeseOliveMushroomPizza`… With *n* toppings you'd need up to 2ⁿ classes.

## The solution
A decorator **is-a** component *and* **has-a** component.
```text
           <<interface>> Pizza  (cost(), desc())
            ▲                    ▲
     Margherita         <<abstract>> ToppingDecorator ◆──▶ Pizza (wrapped)
                           ▲          ▲
                     ExtraCheese    Olives
```
`new Olives(new ExtraCheese(new Margherita()))` → cost = 200 + 50 + 30.

Each layer calls the wrapped object, then adds its own bit. Layers can be stacked in any order, any number of times.

## Decorator vs Inheritance
| Inheritance | Decorator |
|---|---|
| behaviour fixed at compile time | added/removed at run time |
| combinatorial class explosion | one class per feature |

## When to use
- Optional, stackable features: toppings, character power-ups, text formatting (bold + italic), I/O streams (buffered + compressed + encrypted), middleware.
- You can't or don't want to change the original class.

## Pitfalls
- Many tiny wrapper objects can make debugging harder.
- Decorator vs Proxy: both wrap. Decorator **adds features**; Proxy **controls access**.

## Interview questions
<details><summary>Decorator vs inheritance?</summary>

Inheritance fixes behaviour at compile time and explodes combinations; decorators add features at run time by wrapping, one class per feature.

</details>
<details><summary>Decorator vs Proxy?</summary>

Both wrap the same interface. Decorator adds behaviour; Proxy controls access (lazy load, permissions, remote).

</details>
<details><summary>A real-world example of Decorator?</summary>

I/O streams: buffered + compressed + encrypted stream wrappers; HTTP middleware chains.

</details>

## Takeaway
Decorator = "same interface, wrapped with extras". It's OCP for adding features to individual objects.
