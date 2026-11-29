---
title: Iterator Pattern
group: Behavioral Patterns
tone: behavioral
level: Intermediate
tagline: Walk through a collection's elements without exposing how the collection is stored.
source: Coder Army · Lecture 29
---
## The idea in one line
**Give every collection a uniform way to traverse it: `hasNext()` and `next()`.**

> A TV remote's "next channel" button. You don't care whether channels are stored in an array, a list or fetched from satellite — you just press next.

## The problem
A `Playlist` stores songs in a vector today, a linked list tomorrow, a tree later. If clients loop with `playlist.songs[i]`, every storage change breaks them. And different traversals (shuffle, reverse) get duplicated everywhere.

## The solution
```text
 <<interface>> Iterable<T>         <<interface>> Iterator<T>
   + getIterator() ─────────────▶    + hasNext(): bool
        ▲                             + next(): T
     Playlist ──creates──▶ PlaylistIterator / ShuffleIterator
     LinkedList ─creates─▶ LinkedListIterator
     BinaryTree ─creates─▶ InorderIterator (uses a stack)
```
- The collection hands out iterators; the client only uses `hasNext()/next()`.
- Multiple iterators can traverse the same collection independently.
- Different traversal orders = different iterator classes, same interface.

## You already use it!
C++ STL is built on iterators: `begin()`, `end()`, `++it`, `*it`. Range-based `for (auto x : v)` works on anything that provides them. The code shows both the classic GoF style and an STL-compatible one.

## When to use
Custom data structures (trees, graphs, paginated API results), multiple traversal strategies, hiding internal representation.

## Interview questions
<details><summary>Why use iterators instead of exposing the container?</summary>

Clients don't depend on the storage, and you can offer several traversals (in-order, reverse, shuffle).

</details>
<details><summary>How do you make a custom class work with range-based for?</summary>

Provide `begin()` and `end()` returning iterators.

</details>
<details><summary>How do you iterate a binary tree in-order without recursion?</summary>

Use an explicit stack: push all left children, pop, visit, then push the left spine of the right child.

</details>

## Takeaway
Iterator separates *how data is stored* from *how it is walked*.
