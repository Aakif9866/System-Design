---
title: Singleton Pattern
group: Creational Patterns
tone: creational
level: Intermediate
tagline: Guarantee exactly one instance of a class and one global way to reach it — safely across threads.
source: Coder Army · Lecture 10
---
## The idea in one line
**A class that allows only one object of itself, and hands everyone that same object.**

> A country has one Prime Minister at a time. Everyone who asks "who is the PM?" gets the same person.

## Real uses
Logger, configuration manager, database connection pool, cache manager, thread pool — things where two copies would waste resources or disagree with each other.

## How to build one
1. Make the constructor **private** (nobody can `new` it).
2. Delete copy constructor and assignment (nobody can clone it).
3. Provide a **static** `getInstance()` that creates it once and returns it.

## The versions (and why each exists)

| Version | Idea | Thread-safe? | Cost |
|---|---|---|---|
| Lazy, naive | create on first call: `if (!instance) instance = new X;` | ❌ two threads can both see `nullptr` | cheap |
| Lazy + mutex | lock on every call | ✅ | lock every time = slow |
| Double-checked locking | check, lock, check again | ✅ (needs `atomic` in C++) | lock only first time |
| Eager | create at program start | ✅ | memory used even if never needed |
| **Meyers' singleton** | `static X inst;` inside `getInstance()` | ✅ guaranteed since C++11 | ⭐ simplest — use this |

### Why double-check?
```text
Thread A: if (!instance) ──┐
Thread B: if (!instance) ──┤ both true!
Thread A: lock → create → unlock
Thread B: lock → (without 2nd check) create AGAIN ❌
```
The second check inside the lock stops Thread B.

## Pitfalls & interview tips
- Singletons are **global state** — they make unit testing harder. Prefer injecting the instance where possible (DIP).
- Mention Meyers' singleton for C++ and explain why naive lazy init isn't thread-safe — interviewers love this.

## Interview questions
<details><summary>Why is naive lazy initialisation not thread-safe?</summary>

Two threads can both see `instance == nullptr` and both create an object.

</details>
<details><summary>What is the simplest thread-safe singleton in C++?</summary>

Meyers' singleton: `static T& get() { static T inst; return inst; }`. C++11 guarantees thread-safe initialisation of function-local statics.

</details>
<details><summary>Why are singletons criticised?</summary>

They are hidden global state: hard to test, hidden dependencies, lifetime issues. Prefer passing the instance in (DI) where you can.

</details>

## Takeaway
Private constructor + static accessor. In modern C++ a function-local `static` gives you lazy, thread-safe initialisation for free.
