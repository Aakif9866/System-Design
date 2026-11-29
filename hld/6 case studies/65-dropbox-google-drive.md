---
title: Design Dropbox / Google Drive (File Sync)
group: Case Studies
tone: project
level: Advanced
tagline: Chunked uploads, deduplication, metadata vs blocks, sync across devices, and conflict handling.
kind: case-study
---
## Requirements
Upload/download files of any size, sync across devices automatically, share with others, version history. Large files must resume after network failures; small edits to big files should upload only what changed.

## Key idea: split files into blocks
```text
 file.mp4 (300 MB) → 4 MB blocks → hash each (SHA-256) → upload only blocks the server doesn't have
 file metadata = ordered list of block hashes
```
- **Resumable**: a failed upload retries only the missing blocks.
- **Delta sync**: editing one part of a file changes a few blocks; only those are uploaded.
- **Deduplication**: identical blocks (same file uploaded by 1,000 users) are stored once.

## Architecture
```text
 Desktop client: watcher → chunker → local DB (block hashes) ─┐
                                                              ▼
 Block service ─▶ pre-signed URLs ─▶ Object storage (blocks by hash)
 Metadata service ─▶ Postgres (files, versions, block lists, folders, ACLs) — sharded by user/namespace
 Notification service ─▶ long poll / WebSocket: "namespace 42 changed, cursor 1005" ─▶ other devices pull changes
```

## Sync and conflicts
- Each change bumps a **version/cursor** in the namespace; devices ask "what changed since cursor X?".
- Concurrent edits to the same file on two offline devices → can't merge binary files automatically: keep both ("report (Riya's conflicted copy).docx").
- Metadata needs **strong consistency** (transactions); blocks are immutable so storage is simple.

## Interview questions
<details><summary>Why chunk files?</summary>

Resumable uploads, parallel transfer, uploading only changed parts, and deduplicating identical blocks.

</details>
<details><summary>How do other devices learn about changes?</summary>

A notification channel (long poll/WebSocket) tells them the namespace changed; they fetch changes since their last cursor.

</details>
<details><summary>How are edit conflicts resolved?</summary>

For binary files, keep both versions as a conflicted copy; for documents you'd need OT/CRDT collaboration instead.

</details>

## Takeaway
Content-addressed immutable blocks in object storage, strongly consistent metadata with cursors, notifications for sync, conflicted copies for clashes.
