---
title: Design Google Docs (Real-Time Collaboration)
group: Case Studies
tone: project
level: Advanced
tagline: Many cursors in one document: WebSocket sessions, OT/CRDT merging, presence, snapshots and permissions.
kind: case-study
---
## Requirements
Multiple users edit the same document simultaneously and see each other's changes and cursors within ~100 ms; offline edits sync later; version history; sharing with view/comment/edit permissions; millions of documents.

## Architecture
```text
 Browser editor ═══ WebSocket ═══▶ collaboration gateway (stateful, routes by doc_id)
                                         │ consistent hashing: doc_id → document server
                                         ▼
                        Document server (one owner per active doc, in memory):
                          receives ops → OT transform / CRDT merge → assigns revision → broadcasts to all sessions
                          appends ops to op log (Kafka/DB) → periodic snapshot (every N ops) to object storage
 Presence (cursors, selections): ephemeral, broadcast only, never persisted
 Doc metadata + ACLs: Postgres     Comments: separate service     Search: indexer from snapshots
```

## Deep dives
- **One owner per document** makes ordering simple: the document server is the single sequencer for OT. If it dies, another server loads the latest snapshot + ops and takes over.
- **Client protocol**: client sends ops tagged with the revision it's based on; server transforms against ops since then, acks with a new revision; client rebases its pending local ops.
- **Snapshots + op log** = fast load and complete version history ("see changes since yesterday").
- **Offline**: queue ops locally; CRDT-based editors merge naturally on reconnect, OT editors rebase.
- **Permissions** checked when the WebSocket session opens and on every op (a revoked editor must lose write access immediately).

## Interview questions
<details><summary>Why route all editors of a document to one server?</summary>

A single sequencer gives a total order of operations for OT and keeps the live state in one place.

</details>
<details><summary>How do you load a document with a million edits quickly?</summary>

Load the latest snapshot and apply only the operations after it.

</details>
<details><summary>Should cursor positions be stored?</summary>

No, presence is ephemeral: broadcast it, keep it in memory, discard on disconnect.

</details>

## Takeaway
Stateful WebSocket sessions routed by doc id, a single sequencer per doc running OT (or CRDT merge), op log + snapshots for durability and history.
