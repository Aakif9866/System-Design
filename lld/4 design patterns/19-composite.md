---
title: Composite Pattern
group: Structural Patterns
tone: structural
level: Intermediate
tagline: Treat a single object and a group of objects the same way — perfect for trees like file systems.
source: Coder Army · Lecture 19
---
## The idea in one line
**Compose objects into trees, and let clients treat leaves and containers uniformly.**

> A folder can contain files *and* other folders. "What's the size?" works on both: a file returns its size, a folder adds up everything inside.

## The problem
Without the pattern, code is full of `if (isFolder) { loop children } else { ... }`, repeated for size, print, search, delete…

## The solution
```text
          <<interface>> FileSystemItem
            + getSize()  + ls(indent)
              ▲                 ▲
           File (leaf)      Folder (composite) ◆──▶ * FileSystemItem
                            getSize() = Σ child.getSize()
```
- **Component** — common interface.
- **Leaf** — no children, does real work.
- **Composite** — holds children (components!), delegates and aggregates.

Because the composite holds *components*, nesting is unlimited and recursion falls out naturally.

## When to use
- Any **part–whole hierarchy**: file systems, org charts, UI widget trees (panel contains buttons and panels), menus with submenus, a product bundle containing products.

## Pitfalls
- Leaves may be forced to have meaningless methods like `add()` — keep child-management methods only on the composite (safer design) unless uniformity matters more.
- Deep trees → recursion depth; usually fine.

## Interview questions
<details><summary>What problem does Composite solve?</summary>

Treating single objects and groups uniformly in tree structures, so clients don't write `if (isFolder)` everywhere.

</details>
<details><summary>Where do child-management methods go?</summary>

Safest on the composite only (leaves can't be misused); putting `add()` on the component gives uniformity but leaves must reject it.

</details>
<details><summary>Give three examples of Composite.</summary>

File systems, UI widget trees, organisation charts, menus with sub-menus.

</details>

## Takeaway
Composite lets you write `item->getSize()` without caring whether `item` is one file or a million.
