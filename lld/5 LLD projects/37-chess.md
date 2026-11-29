---
title: Build Chess
group: Projects
tone: project
level: Advanced
tagline: Pieces with their own move rules, a board, turn management and check detection — the hardest classic LLD.
source: Coder Army · Lecture 37
---
## Requirements
- 8×8 board, two players (white, black), standard pieces.
- Each piece validates its own moves; no jumping over pieces (except the knight).
- Can't capture your own piece; can't make a move that leaves your king in check.
- Detect check; game ends when a king is captured / checkmate.
- (Extensions: castling, en passant, promotion, move history, undo.)

## Design
```text
 ChessGame
   ├── Board ◆──▶ 8x8 Cell (row, col, Piece*)
   ├── players[2], currentTurn
   ├── moveHistory: vector<Move>              (Command/Memento for undo)
   └── makeMove(from, to)
          1. piece exists & belongs to current player
          2. piece->canMove(board, from, to)   ← polymorphic rule per piece
          3. destination not own piece
          4. simulate → own king not in check
          5. apply, record, switch turn

 <<abstract>> Piece (color)  + canMove(board, from, to) = 0, symbol()
     ▲      ▲       ▲       ▲       ▲      ▲
   King  Queen   Rook   Bishop  Knight  Pawn
 PieceFactory.create(type, color)                       ← Factory
```

## Patterns and why
| Pattern | Use |
|---|---|
| **Polymorphism / Strategy** | each piece owns its movement rule |
| **Factory** | build pieces when setting up the board |
| **Command / Memento** | move history and undo |
| **Observer** | notify UI / spectators of moves |

## The "path clear" helper
Rook, bishop and queen share sliding movement: step `(dr, dc)` from source towards destination and check every in-between cell is empty. Write it **once** on the board, reuse in all three.

## Check detection
After a tentative move, find your king and ask: can **any** opponent piece `canMove` to the king's cell? If yes, the move is illegal. Checkmate = in check and **no** legal move exists.

## Interview questions
<details><summary>Where should move rules live?</summary>

In each piece class (`canMove`), so new pieces don't touch the game loop.

</details>
<details><summary>How do you prevent moves that expose the king?</summary>

Simulate the move, check whether any opponent piece can reach the king, undo if so.

</details>
<details><summary>What helper do rook, bishop and queen share?</summary>

A board `pathClear()` that walks the cells between source and destination.

</details>

## Takeaway
Push rules into the objects that own them (pieces), keep orchestration in the game, and share common geometry in the board.
