---
title: Design a ChatGPT-Style Assistant
group: Case Studies
tone: project
level: Advanced
tagline: Conversations, streaming, file uploads, tools, memory and safety for millions of users.
kind: case-study
---
## Requirements
Multi-turn chat with streaming, conversation history, file/image uploads, web search and code tools, per-plan usage limits, memory of user preferences; tens of millions of users, p95 time to first token < 1.5 s.

## Architecture
```text
 web/mobile ─▶ API gateway (auth, plan quotas in tokens) ─▶ chat service
                                     ├─ conversation store (Postgres/Cassandra: conversations, messages by conv_id + seq)
                                     ├─ context builder: system prompt + memories + trimmed/compacted history + file chunks
                                     ├─ orchestrator: tool loop (web search, code sandbox, file search)
                                     ├─ model gateway ─▶ providers / GPU fleet (routing by plan/task, fallbacks)
                                     ├─ guardrails (input/output classifiers)
                                     └─ SSE stream back to client; persist final message + usage
 uploads ─▶ object storage ─▶ async parse/chunk/embed workers ─▶ per-user vector index
 async: title generation, memory extraction, analytics, eval sampling (queues)
```

## Deep dives
- **Context building** is the core: stable system prompt + tools first (prompt cache), then memories and file context, then recent turns; compact older turns once a threshold is crossed.
- **Streaming** with resumable delivery: assign message ids, let the client reconnect and fetch the completed message if the stream drops.
- **Quotas per plan** in tokens/messages with graceful degradation (smaller model, wait message).
- **Tools** run in isolated sandboxes (code execution) with timeouts; web results are untrusted input.
- **Safety**: input/output moderation, refusal handling, abuse rate limits, audit logs.
- **Storage scale**: billions of messages, partition by conversation id; cold conversations to cheaper storage.

## Interview questions
<details><summary>How do you keep long conversations fast and affordable?</summary>

Cache the stable prefix, compact or summarise older turns, and retrieve only relevant file chunks instead of re-sending whole files.

</details>
<details><summary>What happens if the stream disconnects mid-answer?</summary>

Generation continues server-side (or is cancelled by policy); the message is persisted with its id so the client can resume or fetch it.

</details>
<details><summary>Where do usage limits live?</summary>

In the gateway, as token/message counters per user and plan in a fast store, checked before calling models.

</details>

## Takeaway
A chat assistant is a context-building and orchestration service around a model gateway, with streaming, quotas, tools in sandboxes and async side jobs.
