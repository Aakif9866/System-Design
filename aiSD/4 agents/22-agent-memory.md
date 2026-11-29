---
title: Memory for LLM Applications
group: Agents
tone: behavioral
level: Intermediate
tagline: Short-term context, long-term memory stores, summarisation and compaction for assistants that remember.
---
## Kinds of memory
| Memory | What | Implementation |
|---|---|---|
| **Working (short-term)** | the current conversation/task | the messages array in context |
| **Episodic** | what happened before (past sessions) | summaries of past conversations, searchable |
| **Semantic** | durable facts about the user/world ("prefers Python", "team uses Postgres") | key-value or vector store of extracted facts |
| **Procedural** | how to do things | system prompts, skills, playbooks |

## Managing the context window
Long chats and agent loops overflow context and get expensive.
- **Trim**: drop or truncate old tool results (keep that they happened).
- **Compact / summarise**: replace old turns with a summary (several providers offer server-side compaction).
- **Externalise**: let the agent write notes to a file/memory tool and read them back when needed.

## Long-term memory pipeline
```text
 after each conversation → LLM extracts candidate facts (structured) → dedupe/merge with existing facts
 → store (with source, timestamp, confidence) → at the next session retrieve relevant facts → add to prompt
```

## Pitfalls
Remembering wrong or outdated facts confidently, privacy (users must see/edit/delete memories; respect retention rules), cross-user leakage (strict per-user scoping), and context bloat from dumping every memory into every prompt.

## Interview questions
<details><summary>How do you keep a long-running agent within its context window?</summary>

Clear old tool outputs, compact history into summaries, and store durable notes outside the context to reload on demand.

</details>
<details><summary>How would you add "remembers my preferences" to an assistant?</summary>

Extract stable facts after conversations, store them per user with timestamps, retrieve relevant ones into future prompts, and give users controls to view and delete them.

</details>
<details><summary>What's the risk of long-term memory?</summary>

Stale or wrong facts, privacy and retention obligations, and leaking memories across users.

</details>

## Takeaway
Keep working memory lean (trim, compact), store durable facts deliberately with provenance, and give users control over what's remembered.
