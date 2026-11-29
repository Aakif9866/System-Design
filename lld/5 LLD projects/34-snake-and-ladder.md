---
title: Build Snake & Ladder
group: Projects
tone: project
level: Intermediate
tagline: Board with jumps, dice strategy, player queue and a configurable game — a favourite machine-coding problem.
source: Coder Army · Lecture 34
---
## Requirements
- Board of size 100 with **snakes** (head → tail, go down) and **ladders** (bottom → top, go up).
- Multiple players take turns rolling a die (one or more dice).
- Exact landing on 100 wins (overshoot = stay), or configurable.
- Board, dice and rules should be configurable.

## Design
```text
 Game
   ├── Board  (size, map<int, Jump>)          Jump{start, end}  — snake if end < start
   ├── <<interface>> DiceStrategy ◁── NormalDice(count), CrookedDice (even only)   ← Strategy
   ├── deque<Player>  (turn order)
   └── <<interface>> GameRules ◁── ExactWinRule, OvershootWinRule                   ← Strategy
 BoardFactory: standard() / random(n snakes, m ladders)                            ← Factory
```
Snakes and ladders are the **same thing** — a jump from one cell to another. One `map<int,int>` handles both; no separate classes needed (avoid over-engineering!).

## Turn algorithm
```text
 p = queue.front(); roll = dice.roll()
 next = p.pos + roll
 if next > size: stay (rule)
 while board has jump at next: next = jump[next]    (chains possible)
 p.pos = next; if next == size → p wins (remove or end)
 queue.rotate()
```

## Edge cases
Snake head at 100 (disallow at setup), ladder top on a snake head (chain), cycles in jumps (validate at setup), multiple winners ranking.

## Interview questions
<details><summary>Why not separate Snake and Ladder classes?</summary>

Both are just jumps from one cell to another; a single map handles both (avoid over-engineering).

</details>
<details><summary>What edge cases must you validate?</summary>

Snake head on the last cell, jump cycles, chained jumps, overshooting the final cell.

</details>
<details><summary>Where is Strategy useful here?</summary>

Dice (normal, multiple, crooked) and winning rules.

</details>

## Takeaway
Model the domain minimally: jumps in a map, dice as a strategy, turns as a queue.
