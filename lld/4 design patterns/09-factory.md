---
title: Factory Pattern — Simple, Method & Abstract
group: Creational Patterns
tone: creational
level: Intermediate
tagline: Move "which class do I create?" out of business logic and into one dedicated place.
source: Coder Army · Lecture 9
---
## The idea in one line
**Let a factory decide which concrete class to instantiate, so the caller only knows the interface.**

> You order a burger at a counter. You say "cheese burger" — you don't walk into the kitchen and assemble it. The kitchen is the factory.

## The problem
```cpp
if (type == "basic") b = new BasicBurger();
else if (type == "cheese") b = new CheeseBurger();
```
This creation logic gets copy-pasted wherever burgers are made. New burger = hunt down every `if`. Business code also depends on every concrete class (DIP violation).

## Three flavours

### 1. Simple Factory (not an official GoF pattern, but most common)
One class with one method that returns the right object.
```text
 BurgerFactory.create("cheese") ──▶ CheeseBurger : Burger
```

### 2. Factory Method
Creation is a **virtual method**; each subclass factory decides the product. Used when you have *families of creators*.
```text
 <<abstract>> BurgerShop.createBurger(type)
        ▲                       ▲
 SinghBurgerShop          KingBurgerShop
 → BasicBurger, ...       → BasicWheatBurger, ...
```

### 3. Abstract Factory
A factory that creates a **family of related objects** that must match. A `SinghFactory` makes a burger *and* garlic bread of the same style; you never mix brands.
```text
 <<interface>> MealFactory: createBurger(), createGarlicBread()
       ▲                         ▲
  SinghFactory               KingFactory
```

| | Creates | Extension by |
|---|---|---|
| Simple | one product, chosen by param | editing the factory |
| Factory Method | one product, chosen by subclass | adding a creator subclass |
| Abstract Factory | a family of products | adding a factory family |

## When to use
- Creation logic is complex or repeated.
- The exact type is decided at run time (config, user input).
- Families must stay consistent (UI themes: `DarkButton` + `DarkCheckbox`).

## Interview questions
<details><summary>Factory Method vs Abstract Factory?</summary>

Factory Method: one product, the subclass decides which. Abstract Factory: a family of related products that must match (burger + bread of the same brand).

</details>
<details><summary>Is Simple Factory a GoF pattern?</summary>

No, it's an idiom: a single function choosing a class by parameter. It still breaks OCP because you edit it for new products.

</details>
<details><summary>Why do factories help with DIP?</summary>

Business code depends only on the product interface; the factory is the single place that knows concrete classes.

</details>

## Takeaway
Factories isolate the `new` keyword. Callers depend on interfaces; adding products touches one place.
