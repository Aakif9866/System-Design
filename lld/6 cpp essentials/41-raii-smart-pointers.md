---
title: RAII & Smart Pointers
group: C++ Essentials
tone: concept
level: Beginner
tagline: Tie every resource to an object's lifetime so cleanup is automatic, and never write delete again.
---
## The idea in one line
**RAII (Resource Acquisition Is Initialisation): acquire a resource in a constructor, release it in the destructor. When the object goes out of scope, cleanup happens automatically, even if an exception is thrown.**

> A hotel key card: you get it at check-in (constructor) and hand it back at check-out (destructor). You can't "forget" to return the room because leaving the hotel returns it.

## Why it matters for LLD
Every design-pattern program in this course creates objects. With raw `new`/`delete` you must remember to free them on every path, including early returns and exceptions. RAII makes leaks structurally impossible.

## The three smart pointers
| Pointer | Ownership | Use it for |
|---|---|---|
| `unique_ptr<T>` | exactly one owner, move-only | the default: composition, factories returning objects, strategy members |
| `shared_ptr<T>` | shared, reference counted | genuinely shared ownership (cache entries used by several owners) |
| `weak_ptr<T>` | observes a `shared_ptr` without owning | breaking cycles, observers that shouldn't keep a subject alive |
| raw `T*` / `T&` | **non-owning** | parameters and "uses-a" references (aggregation) |

**Rule:** owning → smart pointer; non-owning → reference or raw pointer. Create with `make_unique` / `make_shared`, never `new`.

## Ownership in UML terms
- **Composition** (`◆`) → `unique_ptr` member or plain value member.
- **Aggregation** (`◇`) → raw pointer or reference to something owned elsewhere.
- **Shared** → `shared_ptr`; watch out for cycles (A → B → A never freed) and break them with `weak_ptr`.

## RAII beyond memory
Files (`std::ofstream`), locks (`std::lock_guard`), sockets, DB connections, timers. Write your own RAII wrapper whenever you `open`/`close` something.

## Interview questions
<details><summary>What happens to a unique_ptr when an exception is thrown?</summary>

Stack unwinding runs its destructor, so the object is freed. That's the core benefit of RAII.

</details>
<details><summary>Why is make_shared preferred over shared_ptr(new T)?</summary>

One allocation for object + control block (faster, better locality) and no leak if another argument's evaluation throws.

</details>
<details><summary>How do you break a shared_ptr cycle?</summary>

Make one direction a `weak_ptr` (typically child → parent or observer → subject) and `lock()` it when needed.

</details>

## Takeaway
Owning pointers are smart pointers, non-owning ones are references. With RAII, cleanup is the compiler's job, not yours.
