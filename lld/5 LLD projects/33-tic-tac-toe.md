---
title: Build Tic-Tac-Toe
group: Projects
tone: project
level: Intermediate
tagline: The classic machine-coding round — board, players, turns, O(1) win checks and extensible rules.
source: Coder Army · Lecture 33
---
## Requirements
- *N×N* board (default 3), two (or more) players with symbols.
- Players take turns; reject invalid moves.
- Detect **win** (row, column, diagonal) and **draw**.
- Notify observers (scoreboard) when the game ends.

## Design
```text
 TicTacToeGame
   ├── Board  (grid, placeMove, isFull)
   ├── deque<Player>  (turn order: pop front, push back)
   ├── <<interface>> WinRule ◁── RowRule, ColRule, DiagonalRule      ← Strategy (rules pluggable)
   └── observers: Scoreboard                                         ← Observer
 Player: name, Symbol (X / O)
 GameFactory.create(type) → standard 3x3 or custom N                 ← Factory
```

## O(1) win check (impress the interviewer)
Instead of scanning the whole board after every move (O(N²)), keep counters:
- `rows[i][player]`, `cols[j][player]`, `diag[player]`, `antiDiag[player]`.
- After a move at (i, j): increment the four counters; if any reaches *N* → win.

## Edge cases
Cell already filled, out-of-range move, game already over, draw when the board fills without a winner.

## Extensions
Undo (Command/Memento), AI player (minimax as a `Player` strategy), online multiplayer (HLD: WebSockets).

## Interview questions
<details><summary>How do you check a win in O(1)?</summary>

Keep per-row, per-column and two diagonal counters (+1 for X, −1 for O); a counter reaching ±N means a win.

</details>
<details><summary>How do you manage turns?</summary>

A deque of players: take the front, push it back after a valid move.

</details>
<details><summary>How would you add an AI player?</summary>

Make Player an interface; an AI implementation picks moves with minimax.

</details>

## Takeaway
Keep game *state* (board), game *flow* (turns), and game *rules* (win strategies) in separate places.
