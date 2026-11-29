---
title: Memento Pattern
group: Behavioral Patterns
tone: behavioral
level: Intermediate
tagline: Capture an object's state as a snapshot so you can restore it later — without breaking encapsulation.
source: Coder Army · Lecture 39
---
## The idea in one line
**The object saves its own state into a memento; a caretaker stores mementos; the object can restore from one.**

> Saving a game before the boss fight. If you lose, you load the save. The save file is opaque to you — only the game knows how to read it.

## The three roles
```text
 Originator (TextEditor)          Memento (EditorSnapshot)        Caretaker (History)
   + save(): Memento     ──────▶   - content, cursor (private)  ◀── stack<Memento>
   + restore(Memento)              (only Originator reads it)        undo() → pop & restore
```
- **Originator** — the object whose state matters. Creates and consumes mementos.
- **Memento** — immutable snapshot. Its internals are private (C++ `friend` lets only the originator read them).
- **Caretaker** — keeps the history (stack for undo, another for redo) but never looks inside.

## Why not just copy fields out?
Making `content` and `cursor` public just so an undo manager can save them breaks encapsulation. Memento keeps the state private while still letting it be stored outside.

## Memento vs Command for undo
| Memento | Command |
|---|---|
| stores **state snapshots** | stores **actions** with inverse operations |
| simple, memory-heavy for big objects | memory-light, every action needs an `undo()` |

Real editors often combine them.

## When to use
Undo/redo in editors, game save points, transaction rollback, form drafts, "version history".

## Pitfalls
Snapshots of large objects cost memory — limit history size or store diffs.

## Interview questions
<details><summary>How does Memento preserve encapsulation?</summary>

The snapshot's internals are private (friend of the originator), so the caretaker stores it without reading it.

</details>
<details><summary>What limits Memento in practice?</summary>

Memory: snapshots of large objects are expensive; cap history or store diffs.

</details>
<details><summary>Who are the three roles?</summary>

Originator (creates/restores), Memento (snapshot), Caretaker (keeps history).

</details>

## Takeaway
Memento gives you time-travel for an object while keeping its internals private.
