---
title: Build Google Docs — Document Editor
group: Projects
tone: project
level: Advanced
tagline: Your first LLD project: a document made of elements, rendered and saved through clean, swappable parts.
source: Coder Army · Lecture 7
---
## Requirements
- A document contains elements: **text**, **image**, **newline**, **tab** (more later: tables, lists).
- Render the document.
- Save it to storage (file today, database tomorrow).

## Step 1 — the naive version (what interviewers expect you to improve)
One `DocumentEditor` class storing `vector<string>` and checking `if (el starts with "img:")` while rendering, plus `saveToFile()` inside. It violates **SRP** (storage + rendering + editing) and **OCP** (new element type = edit the render loop).

## Step 2 — the clean design
```text
 <<interface>> DocumentElement  + render(): string
        ▲            ▲             ▲           ▲
  TextElement   ImageElement   NewLine     TabSpace

 Document ◆──▶ * DocumentElement        (holds elements, renders them)

 <<interface>> Persistence  + save(data)
        ▲               ▲
  FileStorage     DBStorage

 DocumentEditor ──▶ Document, Persistence   (client-facing API: addText, addImage, render, save)
```

## Principles at work
| Principle | Where |
|---|---|
| SRP | `Document` holds content, `Persistence` saves, `DocumentEditor` coordinates |
| OCP | new element = new `DocumentElement` subclass, nothing else changes |
| DIP | editor depends on `Persistence` interface; storage is injected |
| Composite (preview) | a `Table` element could hold other elements |

## Rendering cache
Rendering a big doc repeatedly is wasteful. The editor caches the rendered string and invalidates it when content changes — a tiny taste of HLD caching inside LLD.

## Extensions to discuss
Undo/redo (Command or Memento), collaborative editing (Observer + operational transforms / CRDTs in HLD), export to PDF (Visitor), formatting like bold/italic (Decorator).

## Interview questions
<details><summary>Which SOLID principles does the clean Google Docs design apply?</summary>

SRP (document vs storage vs editor), OCP (new element types), DIP (editor depends on a Persistence interface).

</details>
<details><summary>How would you add undo/redo?</summary>

Command (each edit has undo) or Memento (snapshots of the document).

</details>
<details><summary>How would collaborative editing change the design?</summary>

Edits become operations broadcast to peers (Observer at LLD, WebSockets + OT/CRDT at HLD).

</details>

## Takeaway
Elements behind one interface + storage behind another = a document editor that grows without rewrites.
