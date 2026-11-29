---
title: Const-Correctness, References & Value Semantics
group: C++ Essentials
tone: concept
level: Beginner
tagline: Pass, return and protect data the right way so interfaces say exactly what they promise.
---
## The idea in one line
**`const` is a promise checked by the compiler: "I won't change this". Use it everywhere you can, and pass objects by reference to avoid copies.**

## How to pass parameters
| Situation | Signature |
|---|---|
| small, cheap type (int, double, pointer) | `void f(int x)` |
| read a big object | `void f(const Order& o)` |
| modify the caller's object | `void f(Order& o)` |
| take ownership / store a copy | `void f(Order o)` then `std::move` it into a member |
| optional "maybe nothing" | `const Order*` or `std::optional<Order>` |

## const member functions
`double total() const;` promises not to modify the object. Only `const` methods can be called on a `const` object or through a `const&`, so forgetting `const` on getters breaks callers.

## Returning
- Return **by value** for new objects (moves make it cheap).
- Return `const T&` to internal data only when the object outlives the reference.
- **Never** return a reference to a local variable (dangling reference).

## Encapsulation link
A getter returning a non-const reference (`vector<Item>& items()`) lets callers bypass your validation. Return `const vector<Item>&` instead.

## Interview questions
<details><summary>Pointer vs reference?</summary>

A reference must be bound at creation, can't be null and can't be reseated. A pointer can be null and re-pointed. Use references unless "no object" is a valid state.

</details>
<details><summary>What is `mutable` for?</summary>

Members that can change inside `const` methods without changing the logical state, such as a cache or a mutex.

</details>
<details><summary>`const int* p` vs `int* const p`?</summary>

First: pointer to const int (can't change the value). Second: const pointer to int (can't re-point). Read right to left.

</details>

## Takeaway
`const` by default, references for big objects, value returns for new objects, and never hand out mutable access to internals.
