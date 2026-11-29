---
title: SOLID Part 2 — LSP, ISP & DIP
group: Foundations
tone: concept
level: Beginner
tagline: Children must honour the parent's promises, interfaces stay small, and high-level code depends on abstractions.
source: Coder Army · Lecture 6
---
## L — Liskov Substitution Principle
> **Anywhere you use a parent, you must be able to plug in any child without breaking the program.**

**Classic violation:** `Account` has `deposit()` and `withdraw()`. Then you add `FixedDepositAccount : Account`, but FDs can't withdraw, so `withdraw()` throws. Any code looping over `Account*` and calling `withdraw()` now crashes. The child **broke the parent's promise**.

**Fix:** split the hierarchy by capability.
```text
        DepositOnlyAccount  (deposit)
                ▲
     WithdrawableAccount    (deposit + withdraw)
         ▲            ▲
   SavingsAccount  CurrentAccount        FixedDepositAccount ──▷ DepositOnlyAccount
```
Code that needs withdraw takes a `WithdrawableAccount&` — an FD can never sneak in.

### LSP rules a child must follow
- **Signature rules:** same/compatible parameters; return the same or a narrower type; don't throw new kinds of exceptions.
- **Property rules:** keep the parent's **invariants** (e.g. balance ≥ 0) and **history** (don't make an immutable field mutable).
- **Method rules:** don't strengthen **preconditions** (parent accepts any amount > 0, child can't demand > 1000); don't weaken **postconditions** (if parent guarantees balance reduces, child must too).

> Quick test: if a child needs to override a method just to throw "not supported", LSP is broken.

## I — Interface Segregation Principle
> **Clients shouldn't be forced to depend on methods they don't use.**

A `Shape` interface with `area()` *and* `volume()` forces `Square` to implement `volume()` as a fake. **Fix:** `TwoDShape { area() }` and `ThreeDShape { area(); volume(); }`. Many small interfaces beat one fat one.

## D — Dependency Inversion Principle
> **High-level modules should not depend on low-level modules. Both should depend on abstractions.**

**Violation:** `UserService` creates `MySQLDatabase` directly inside itself. Switching to MongoDB means editing `UserService`, and you can't unit-test it without a real MySQL.

**Fix:** `UserService` depends on a `Database` interface, and the concrete database is **injected** (passed in via constructor). This is **Dependency Injection** — the technique that implements DIP.

```text
 UserService ──▶ <<interface>> Database ◁── MySQLDatabase
                                        ◁── MongoDatabase
```

## SOLID cheat sheet

| Letter | Smell that tells you it's broken |
|---|---|
| S | Class name contains "And" / "Manager" doing 5 things |
| O | `if (type == ...)` chains that grow with every feature |
| L | Child overrides a method to throw or do nothing |
| I | Classes implementing methods with empty bodies |
| D | `new ConcreteThing()` inside business logic |

## Interview questions
<details><summary>Give an LSP violation.</summary>

A `FixedDepositAccount` inheriting `withdraw()` and throwing "not supported". Code that works with any Account now breaks. Fix by splitting the hierarchy by capability.

</details>
<details><summary>DIP vs dependency injection?</summary>

DIP is the principle (depend on abstractions). Dependency injection is the technique (pass the concrete dependency in, e.g. via the constructor).

</details>
<details><summary>How does ISP help testing?</summary>

Small interfaces mean small fakes: a test double implements only the two methods the class actually uses.

</details>

## Takeaway
LSP keeps inheritance honest, ISP keeps interfaces lean, DIP keeps business logic independent of details. Together with SRP + OCP, they're the "why" behind every design pattern that follows.
