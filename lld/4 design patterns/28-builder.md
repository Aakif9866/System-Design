---
title: Builder Pattern — Classic & Step Builder
group: Creational Patterns
tone: creational
level: Intermediate
tagline: Construct complex objects step by step with readable code instead of a 10-argument constructor.
source: Coder Army · Lecture 28
---
## The idea in one line
**Separate the construction of a complex object from its representation, building it piece by piece.**

> Ordering at Subway: bread → protein → veggies → sauces. You build the sandwich step by step; optional steps can be skipped.

## The problem — telescoping constructors
```cpp
HttpRequest r("https://api.x.com", "POST", {}, "{...}", 30, true, false, 3);  // what is 'true'??
```
Many optional fields → many constructor overloads, unreadable call sites, easy to swap two `int`s by mistake.

## Classic builder (fluent)
```cpp
auto req = HttpRequest::Builder("https://api.x.com")
              .method("POST")
              .header("Auth", "token")
              .body("{...}")
              .timeout(30)
              .build();       // validates, then creates
```
- The **product** has a private constructor; only the builder can create it.
- Each setter returns `*this` → method chaining.
- `build()` is the one place to **validate** (e.g. POST needs a body).
- The product can be **immutable** after construction.

## Step builder — enforce order at compile time
Each step returns a *different* interface exposing only the next valid step:
```text
 UrlStep.url() ──▶ MethodStep.method() ──▶ OptionalStep.header()/timeout()/build()
```
You literally cannot call `build()` before `url()` — the compiler won't let you.

## Director (optional)
A class that knows common recipes: `director.buildVegSandwich(builder)`.

## When to use
Objects with many optional parts: HTTP requests, SQL queries, documents/reports, game characters, pizzas, config objects.

## Builder vs Factory
Factory: *which* class to create (one call). Builder: *how* to assemble one complex object (many calls).

## Interview questions
<details><summary>Builder vs telescoping constructors?</summary>

Builders name each optional field, validate once in `build()` and keep the product immutable; telescoping constructors are unreadable and error-prone.

</details>
<details><summary>What is a step builder?</summary>

Each step returns a different type exposing only the next valid step, so required order is enforced at compile time.

</details>
<details><summary>Builder vs Factory?</summary>

Factory chooses which class to create in one call; Builder assembles one complex object step by step.

</details>

## Takeaway
Builder turns unreadable constructors into self-documenting, validated, step-by-step construction.
