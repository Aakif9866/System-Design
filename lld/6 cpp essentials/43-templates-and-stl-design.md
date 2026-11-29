---
title: Templates & STL-Based Design
group: C++ Essentials
tone: concept
level: Intermediate
tagline: Write code once for many types, and lean on STL containers and algorithms instead of hand-rolled loops.
---
## The idea in one line
**A template is a blueprint the compiler fills in per type. Static polymorphism (templates) costs nothing at run time; dynamic polymorphism (virtual) gives run-time flexibility.**

## Function and class templates
```cpp
template <typename T>
T maxOf(T a, T b) { return a > b ? a : b; }

template <typename T>
class Repository { std::unordered_map<int, T> items; /* add, find, remove */ };
```
A generic `Repository<T>` gives you `Repository<User>`, `Repository<Order>`… with one implementation, which is common in LLD answers.

## Static vs dynamic polymorphism
| Virtual functions | Templates |
|---|---|
| choose behaviour at **run time** | choose at **compile time** |
| one compiled copy, vtable call | code generated per type, can inline |
| needed when the type is decided by input/config | great for containers, algorithms, policies |

**Policy-based design:** pass a strategy as a template parameter (`Cache<Key, Value, LruPolicy>`). It's Strategy, resolved at compile time.

## STL you should reach for
| Need | STL |
|---|---|
| dynamic array | `vector` |
| key → value, O(1) | `unordered_map` |
| sorted keys, range queries | `map` / `set` (red-black tree) |
| FIFO / LIFO | `queue`, `stack`, `deque` |
| priority (min/max) | `priority_queue` |
| O(1) move-to-front list | `list` (+ `unordered_map` for LRU) |
| algorithms | `sort`, `find_if`, `count_if`, `accumulate`, `lower_bound`, `partition` |

Using `sort` + a lambda is clearer and less buggy than a hand-written loop, and interviewers notice.

## Concepts (C++20) in one line
`template <std::integral T>` constrains templates with readable errors. Mention it if asked about modern C++.

## Interview questions
<details><summary>When would you choose a template over an interface?</summary>

When the type is known at compile time and performance matters (containers, numeric code, policies). Use interfaces when the concrete type is decided at run time.

</details>
<details><summary>map vs unordered_map?</summary>

`map` is ordered (O(log n), supports range queries); `unordered_map` is hashed (average O(1), no order).

</details>
<details><summary>Why are templates usually defined in headers?</summary>

The compiler needs the full definition at the point of use to generate code for each type.

</details>

## Takeaway
Templates for "same logic, many types", virtual functions for "different behaviour chosen at run time", and STL before hand-written data structures.
