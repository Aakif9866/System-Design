---
title: Collaborative Editing — CRDT vs OT
group: Async & Events
tone: structural
level: Advanced
tagline: How Google Docs and Figma merge concurrent edits so everyone converges to the same document.
---
## The problem
Alice and Bob edit "CAT" at the same time: Alice inserts "S" at position 3, Bob deletes position 0. Applying each other's operations naively gives different documents. We need **convergence**: all replicas end up identical, and user intent is preserved.

## Operational Transformation (OT) — Google Docs
Operations are **transformed** against concurrent operations before applying.
```text
 doc "CAT"   Alice: insert("S", 3)      Bob: delete(0)
 Bob receives Alice's op: transform insert(3) against delete(0) → insert("S", 2)
 both end with "ATS"
```
Usually needs a **central server** to order operations. Correct transformation functions are notoriously hard to get right.

## CRDTs (Conflict-free Replicated Data Types) — Figma, Automerge, Yjs
Data structures designed so concurrent updates **commute**: apply them in any order, get the same result. No central ordering needed (works offline and peer-to-peer).
- **G-Counter**: each replica counts its own increments; merge = per-replica max; value = sum.
- **LWW-Register**: last write wins by timestamp.
- **OR-Set**: adds and removes tagged with unique ids.
- **Sequence CRDTs (RGA, Yjs)**: each character gets a unique, ordered id, so inserts never collide.

| | OT | CRDT |
|---|---|---|
| Coordination | central server orders ops | none required |
| Offline / P2P | hard | natural |
| Metadata | small | larger (ids per element, tombstones) |
| Used by | Google Docs | Figma, Notion-like apps, Yjs, Automerge |

## System around it
WebSocket gateway, a document service holding the authoritative state in memory per doc (sharded by doc id), periodic **snapshots + operation log** in storage, presence (cursors) as ephemeral messages.

## Interview questions
<details><summary>Why can't we just use last-write-wins for a text document?</summary>

Two people typing in different paragraphs would overwrite each other's work; we need character-level merging that preserves both intents.

</details>
<details><summary>What does "commutative" buy CRDTs?</summary>

Replicas can apply updates in any order (and receive them late or twice, if idempotent) and still converge, with no central coordinator.

</details>
<details><summary>How do you store a collaborative doc durably?</summary>

Append operations to a log and periodically write snapshots; reload = latest snapshot + operations after it.

</details>

## Takeaway
OT transforms ops via a central server; CRDTs make ops commute so replicas converge anywhere. Both sit behind a WebSocket gateway with snapshots + op logs.
