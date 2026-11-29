---
title: UML — Class & Sequence Diagrams
group: Foundations
tone: concept
level: Beginner
tagline: The shared drawing language for designs — structure (class) and behaviour over time (sequence).
source: Coder Army · Lecture 4
---
## Why UML?
Before writing 500 lines, you sketch. **UML (Unified Modeling Language)** is the standard way to sketch software so any engineer can read it. In interviews you draw it first, then code it.

UML has two families:
- **Structural** — what exists (→ **class diagram**)
- **Behavioural** — what happens over time (→ **sequence diagram**)

## Class diagram — a box per class
```text
┌───────────────────────┐
│ BankAccount           │  ← name
├───────────────────────┤
│ - balance: double     │  ← attributes   (- private, + public, # protected)
│ - owner: string       │
├───────────────────────┤
│ + deposit(amt): void  │  ← methods
│ + getBalance(): double│
└───────────────────────┘
```
Abstract classes/interfaces are written in *italics* or tagged `<<interface>>`.

## The relationships (learn these arrows!)

| Relationship | Meaning | Arrow | Example |
|---|---|---|---|
| **Inheritance** (generalisation) | is-a | solid line, hollow triangle `──▷` | `Dog ──▷ Animal` |
| **Realisation** | implements interface | dashed, hollow triangle `- -▷` | `UPI - -▷ PaymentMethod` |
| **Association** | knows / uses | plain line `──>` | `Student ──> Course` |
| **Aggregation** | has-a, parts can live alone | hollow diamond `◇──` | `Team ◇── Player` |
| **Composition** | has-a, parts die with whole | filled diamond `◆──` | `House ◆── Room` |
| **Dependency** | temporarily uses | dashed arrow `- ->` | `Printer - -> Document` (as a param) |

**Aggregation vs composition:** delete a team → players still exist (aggregation). Demolish a house → its rooms are gone (composition). In C++, composition is usually a member object or `unique_ptr`; aggregation is a pointer/reference to something owned elsewhere.

Multiplicity goes at the line ends: `1`, `0..1`, `*`, `1..*`.

## Sequence diagram — who calls whom, in order
```text
 User        ATM          Bank
  │ insertCard │            │
  │──────────▶│ verifyPin  │
  │            │──────────▶│
  │            │◀── ok ─────│
  │ withdraw(500)           │
  │──────────▶│ debit(500) │
  │            │──────────▶│
  │◀── cash ───│            │
```
- Vertical dashed lines = **lifelines** (objects over time).
- Solid arrow = call; dashed arrow back = return.
- Boxes like `alt` / `loop` show conditions and repetition.

## Interview tips
- Draw the class diagram first, keep it to the core 6–10 classes.
- Use a sequence diagram for the single most important flow (e.g. "place order").

## Interview questions
<details><summary>Aggregation vs composition?</summary>

Both are has-a. In composition the part's lifetime is owned by the whole (House–Room). In aggregation the part can live independently (Team–Player).

</details>
<details><summary>When do you draw a sequence diagram?</summary>

For the one or two most important flows (place order, withdraw cash) to show which object calls which, in what order.

</details>
<details><summary>What does a dashed arrow with a hollow triangle mean?</summary>

Realisation: a class implements an interface.

</details>

## Takeaway
Class diagrams show **structure**, sequence diagrams show **behaviour**. The code below implements the exact relationships from the table.
