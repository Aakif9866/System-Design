---
title: Prototype Pattern
group: Creational Patterns
tone: creational
level: Intermediate
tagline: Create new objects by cloning an existing, pre-configured one instead of building from scratch.
source: Coder Army · Lecture 36
---
## The idea in one line
**Ask an object to copy itself (`clone()`), so you don't need to know its concrete class or redo expensive setup.**

> Photocopying a filled-in form and changing only the name, instead of filling a blank form every time.

## The problem
- Building an object is expensive (DB calls, parsing, heavy configuration).
- Or you have a `Shape*` and want a copy, but don't know if it's a `Circle` or `Rectangle` — `new ???(*shape)` doesn't work through a base pointer.

## The solution
```text
 <<interface>> Prototype
   + clone(): unique_ptr<Prototype>
        ▲                    ▲
   NPC ("Goblin" template)   Document template
   clone() { return make_unique<NPC>(*this); }  ← copy constructor does the work

 PrototypeRegistry: map<string, Prototype>  → registry.create("goblin")
```
- `clone()` is **virtual**, so the right concrete copy is made through a base pointer.
- A **registry** stores ready-made templates by key.

## Shallow vs deep copy (the interview question)
- **Shallow copy** copies pointers → both objects share the same inner data. Changing one changes the other.
- **Deep copy** copies the pointed-to data too → fully independent.

In C++, if your class holds raw pointers, the default copy constructor is shallow. Use value members / `unique_ptr` with a proper copy, or write the copy constructor yourself.

## When to use
Game enemies/NPC templates, document/email templates, cached config objects, undo snapshots, objects whose creation is costly.

## Interview questions
<details><summary>Shallow vs deep copy?</summary>

Shallow copies pointers so copies share inner data; deep copies the pointed-to data too.

</details>
<details><summary>Why does clone() need to be virtual?</summary>

So copying through a base pointer creates the correct derived type.

</details>
<details><summary>When is Prototype useful?</summary>

When construction is expensive or the concrete type is unknown at the call site (game templates, document templates).

</details>

## Takeaway
Prototype = "copy this and tweak". Make `clone()` virtual and get the deep vs shallow copy right.
