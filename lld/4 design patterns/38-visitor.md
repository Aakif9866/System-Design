---
title: Visitor Pattern
group: Behavioral Patterns
tone: behavioral
level: Advanced
tagline: Add new operations to a stable set of classes without modifying them — using double dispatch.
source: Coder Army · Lecture 38
---
## The idea in one line
**Move an operation out of the classes into a separate "visitor" object that has one method per class.**

> A tax inspector visits a factory, a shop and a home. Each place just lets the inspector in (`accept`); the inspector knows how to assess each type. Next month a health inspector visits the same places — no changes to the buildings.

## The problem
Shapes `Circle`, `Rectangle`, `Triangle`. You need area, perimeter, export-to-SVG, export-to-JSON… Adding every new operation into every shape class bloats them and violates SRP/OCP.

## The solution
```text
 <<interface>> Shape                <<interface>> ShapeVisitor
   + accept(v)                        + visit(Circle&)
      ▲      ▲      ▲                 + visit(Rectangle&)
  Circle  Rectangle Triangle          + visit(Triangle&)
  accept(v) { v.visit(*this); }           ▲              ▲
                                    AreaVisitor    SvgExportVisitor
```

## Double dispatch (why `accept` exists)
`shape->accept(visitor)` → 1st dispatch picks the right **shape** (virtual `accept`).
Inside, `visitor.visit(*this)` → 2nd dispatch picks the right **visitor method** (overload on the concrete type of `*this`).
Two virtual calls together choose the method based on **both** the shape type and the visitor type.

## Trade-off (know this for interviews)
| Easy | Hard |
|---|---|
| Add a new **operation** (new visitor class) | Add a new **element type** (every visitor must change) |

So use Visitor when the class hierarchy is **stable** and operations keep growing.

## When to use
Compilers (AST nodes visited by type-checker, optimiser, code generator), document export (PDF/HTML), shopping cart tax/discount calculation, file-system scanners.

## Modern C++ note
`std::variant` + `std::visit` gives the same double dispatch without inheritance.

## Interview questions
<details><summary>What is double dispatch?</summary>

Choosing the method based on two run-time types: `shape->accept(v)` picks the shape, `v.visit(*this)` picks the visitor overload.

</details>
<details><summary>When is Visitor a bad idea?</summary>

When element types change often: every new element forces changes in every visitor.

</details>
<details><summary>Modern C++ alternative to Visitor?</summary>

`std::variant` with `std::visit`.

</details>

## Takeaway
Visitor keeps data classes stable and puts each new operation in its own class.
