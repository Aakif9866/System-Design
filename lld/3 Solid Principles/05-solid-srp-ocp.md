---
title: SOLID Part 1 — SRP & OCP
group: Foundations
tone: concept
level: Beginner
tagline: One reason to change per class, and add features by extending — not by editing working code.
source: Coder Army · Lecture 5
---
## Why principles?
Code without principles suffers from three diseases:
- **Hard to maintain** — one change breaks five unrelated things.
- **Hard to read** — giant classes doing everything.
- **Bug-prone** — every edit to working code is a chance to break it.

**SOLID** = five principles by Robert C. Martin (Uncle Bob):
**S**ingle Responsibility · **O**pen/Closed · **L**iskov Substitution · **I**nterface Segregation · **D**ependency Inversion.

## S — Single Responsibility Principle
> **A class should have only one reason to change.**

Think of a restaurant: the chef cooks, the waiter serves, the cashier bills. If the chef also did billing, a GST change would mean retraining the chef.

**Violation** — a `ShoppingCart` that:
1. stores products ✅ (its real job)
2. calculates total
3. prints the invoice
4. saves to the database

Three different reasons to change (pricing rules, invoice format, database). **Fix:** split into `ShoppingCart`, `CartInvoicePrinter`, `CartStorage`. Each class is small, testable and changes for one reason.

> SRP doesn't mean "one method per class". It means "one *actor* / *reason* drives its changes".

## O — Open/Closed Principle
> **Open for extension, closed for modification.**

Once a class is tested and shipped, you shouldn't keep editing it for every new requirement. You should be able to *add* new behaviour by writing *new* code.

**Violation** — `CartStorage` with `saveToSQL()`, `saveToMongo()`, `saveToFile()`… every new database = editing the class (and risking the old ones).

**Fix** — an abstraction:
```text
          <<interface>> Persistence
              + save(cart)
        ┌──────────┼───────────┐
   SQLPersistence  MongoPersistence  FilePersistence   ← add more without touching others
```
New database? Write a new class. Existing code is untouched.

**How OCP is achieved:** abstraction + polymorphism (interfaces / virtual functions). It's the reason Strategy, Decorator, Factory and most patterns exist.

## Interview tips
- When you spot an `if/else` or `switch` on a "type", OCP is usually being violated.
- Don't over-apply: you don't need an interface for something that will never vary.

## Interview questions
<details><summary>Explain SRP with an example.</summary>

A class should have one reason to change. A `ShoppingCart` that also prints invoices and saves to the DB changes for three reasons; split into Cart, InvoicePrinter and CartStorage.

</details>
<details><summary>How do you achieve the Open/Closed Principle?</summary>

Depend on an abstraction and add new behaviour as new implementations (polymorphism), so existing tested classes are not edited.

</details>
<details><summary>What code smell usually signals an OCP violation?</summary>

An `if/else` or `switch` on a type that grows every time a new variant is added.

</details>

## Takeaway
**SRP** keeps classes small and focused; **OCP** lets you grow features by adding classes instead of editing tested ones. Compare with your own `1_SRP` and `2_OCP` folders.
