---
title: Null Object Pattern & Anti-Patterns
group: Behavioral Patterns
tone: behavioral
level: Advanced
tagline: Replace null checks with a do-nothing object — and learn the anti-patterns to avoid in real codebases.
source: Coder Army · Lecture 40
---
## Null Object — the idea in one line
**Instead of returning `nullptr`, return an object that implements the interface but does nothing (safely).**

> A "guest" user on a website. Instead of checking `if (user != null)` everywhere, guests are a `GuestUser` object whose `getDiscount()` returns 0 and whose `getName()` returns "Guest".

### The problem
```cpp
Logger* log = getLogger();
if (log) log->info("start");   // repeated 200 times...
```
Forget one check → crash.

### The solution
```text
 <<interface>> Logger ◁── ConsoleLogger (real)
                      ◁── NullLogger    (empty methods)
```
Callers always get a valid object, so they never check for null. The "do nothing" behaviour is explicit and lives in one class.

**Use it** when "absence" has a sensible default behaviour (no-op logger, guest user, empty iterator, no discount). **Don't use it** when absence is an error the caller must handle — then use `std::optional` or an exception.

## Anti-patterns — what NOT to do

| Anti-pattern | Symptom | Fix |
|---|---|---|
| **God object** | One class knows/does everything (`AppManager` with 4,000 lines) | SRP — split by responsibility |
| **Spaghetti code** | Tangled control flow, no structure | Small functions, clear layers |
| **Golden hammer** | Using one favourite pattern/tool for everything | Pick the simplest thing that fits |
| **Singleton abuse** | Globals in disguise everywhere | Dependency injection |
| **Copy-paste programming** | Same logic in 6 places | Extract a function/class |
| **Premature optimisation** | Micro-tuning before measuring | Make it right, then measure |
| **Over-engineering** | Interfaces + factories for code that never varies | YAGNI — add abstraction when the 2nd case appears |
| **Magic numbers/strings** | `if (status == 3)` | Named constants / enums |
| **Lava flow** | Dead code nobody dares delete | Delete it; version control remembers |
| **Poltergeist** | Classes that exist only to call another class | Inline them |

## The meta-lesson of the whole LLD course
Patterns are **tools, not goals**. Start simple; when you feel pain (a growing `if/else`, a class doing two jobs, a change that touches many files), reach for the principle or pattern that removes exactly that pain.

## Interview questions
<details><summary>Null Object vs std::optional?</summary>

Null Object fits when absence has a sensible default behaviour (no-op logger). Use optional or an error when the caller must handle absence.

</details>
<details><summary>Name three anti-patterns.</summary>

God object, golden hammer, copy-paste programming (also singleton abuse, premature optimisation, magic numbers).

</details>
<details><summary>How do you avoid over-engineering in an interview?</summary>

Start simple, add a pattern only when a requirement creates the pain it removes, and say why.

</details>

## Takeaway
Null Object removes null checks by making "nothing" a real, harmless object. Anti-patterns are the warning signs that design has gone wrong.
