---
title: Move Semantics & the Rule of 0/3/5
group: C++ Essentials
tone: concept
level: Intermediate
tagline: Transfer resources instead of copying them, and know exactly which special members a class needs.
---
## The idea in one line
**A move steals the internals of an object that is about to die, instead of copying them. `std::move` doesn't move anything: it just says "you may steal from this".**

> Moving house: you don't build a copy of every piece of furniture and burn the old ones; you put the same furniture in a truck.

## lvalues and rvalues
- **lvalue**: has a name, you can take its address (`buffer`).
- **rvalue**: a temporary about to vanish (`makeBuffer()`, `std::move(buffer)`).
- `T&&` parameters bind to rvalues, so you can implement a cheap "move" path.

## The special member functions
| Function | Signature |
|---|---|
| Destructor | `~T()` |
| Copy constructor | `T(const T&)` |
| Copy assignment | `T& operator=(const T&)` |
| Move constructor | `T(T&&) noexcept` |
| Move assignment | `T& operator=(T&&) noexcept` |

## The rules
- **Rule of 0** (preferred): use members that manage themselves (`string`, `vector`, `unique_ptr`) and write **none** of the five. The compiler generates correct ones.
- **Rule of 3** (pre-C++11): if you need a custom destructor, you need copy constructor and copy assignment too.
- **Rule of 5**: if you manage a raw resource, write all five, and mark moves `noexcept` so `vector` uses them when it grows.

## Where it shows up in LLD
Returning objects from factories (`return make_unique<...>()`), pushing strategies into containers, builders returning products. Moves make these essentially free.

## Interview questions
<details><summary>Why should move constructors be noexcept?</summary>

`std::vector` only moves elements during reallocation if the move can't throw; otherwise it copies to keep its strong exception guarantee.

</details>
<details><summary>What state is a moved-from object in?</summary>

Valid but unspecified: you may destroy it or assign to it, but don't rely on its value.

</details>
<details><summary>Should you return std::move(local)?</summary>

No. Return by value (`return local;`); copy elision / implicit move already applies, and `std::move` can disable elision.

</details>

## Takeaway
Prefer the Rule of 0. When you must own a raw resource, write all five and make moves `noexcept`.
