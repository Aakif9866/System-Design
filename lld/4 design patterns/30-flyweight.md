---
title: Flyweight Pattern
group: Structural Patterns
tone: structural
level: Advanced
tagline: Share the common, heavy part of millions of similar objects to save memory.
source: Coder Army · Lecture 30
---
## The idea in one line
**Split object state into *intrinsic* (shared, immutable) and *extrinsic* (unique, passed in), and share the intrinsic part.**

> A game forest with 1,000,000 trees. Each tree's mesh and bark texture (10 MB) is the same for every oak — only its x, y position differs. Store the texture once, not a million times.

## Intrinsic vs Extrinsic

| Intrinsic (shared) | Extrinsic (per object) |
|---|---|
| stored *inside* the flyweight | stored by the client / passed to methods |
| immutable | changes per instance |
| tree type, texture, colour, font glyph | x, y position, size, character position |

## Structure
```text
 Client (Forest) ── stores (x, y, TreeType*) for each tree
       │
 FlyweightFactory (TreeFactory)
   map<string, TreeType>  →  returns existing type or creates once
       │
 Flyweight (TreeType: name, color, texture)  +  draw(x, y)  ← extrinsic passed in
```

## The math
1,000,000 trees × 10 KB texture = **~10 GB**. With 3 shared tree types: 3 × 10 KB + 1,000,000 × (2 ints + pointer) ≈ **~16 MB**.

## When to use
- Huge numbers of similar objects: game particles/bullets/trees, characters in a text editor (glyph shared, position extrinsic), map markers, chess pieces in an engine's search tree.
- Memory is the bottleneck and most state can be shared.

## Pitfalls
- More complex code; extrinsic state must be supplied on every call.
- Flyweights must be **immutable**, or one change affects every user.
- Thread-safety of the factory if used concurrently.

## Interview questions
<details><summary>Intrinsic vs extrinsic state?</summary>

Intrinsic is shared and immutable (texture, glyph shape), stored in the flyweight. Extrinsic is per-object (position) and passed in.

</details>
<details><summary>Why must flyweights be immutable?</summary>

Many contexts share one object; mutating it would change all of them.

</details>
<details><summary>Real-world example of flyweight?</summary>

Characters in a text editor, trees/bullets in games, string interning.

</details>

## Takeaway
Flyweight = caching objects by their shared state. Same idea as string interning.
