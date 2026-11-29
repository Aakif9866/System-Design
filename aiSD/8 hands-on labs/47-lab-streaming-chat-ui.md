---
title: "Lab: Streaming Chat UI in Next.js"
group: Hands-on Labs
tone: project
level: Beginner
difficulty: Beginner
stack: Next.js · Anthropic SDK · SSE
kind: project
tagline: A polished chat interface that streams tokens, supports stop/regenerate, renders markdown and code, and stores conversations.
---
## What you'll build
A Next.js chat app (Klyro-styled) that streams model output token by token through a route handler, with stop, regenerate, markdown/code rendering and saved conversations.

## What you'll learn
[Streaming](/ai/14-streaming-responses/) · [LLM basics](/ai/02-llm-basics-for-engineers/) · [ChatGPT-style assistant](/ai/35-chatgpt-style-assistant/) · [Token limits](/ai/15-token-rate-limits-quotas/)

## Architecture
```text
 React client ── POST /api/chat (messages) ──▶ Next.js route handler
     ◀── text/event-stream ──                     client.messages.stream(...) → forward text deltas as SSE
 stop button → AbortController → route aborts the upstream stream
 on completion → save message + usage (Postgres) ; conversation sidebar
```

## Stack & libraries
| Concern | Library |
|---|---|
| App | `next` (App Router, route handlers return a `ReadableStream`) |
| LLM | `@anthropic-ai/sdk` streaming |
| Markdown | `react-markdown` + `remark-gfm` + `shiki` for code |
| Storage | Postgres + `drizzle-orm` (or SQLite to start) |
| Styling | the Klyro tokens from this site |

## Milestones
- [ ] Route handler that streams text deltas as SSE from the SDK stream
- [ ] Client that reads the stream and appends tokens smoothly
- [ ] Stop button wired to AbortController, cancelling the upstream request
- [ ] Regenerate last answer; edit and resend a user message
- [ ] Markdown and syntax-highlighted code with copy buttons
- [ ] Persist conversations and usage; sidebar of past chats
- [ ] Handle errors (429, network) with retry UI
- [ ] Check streaming works behind your reverse proxy (no buffering)

## Done when
First tokens appear in under a second, stop truly cancels generation, and conversations survive a reload.

## Stretch goals
Plug in the RAG tutor (lab 41) with citation chips · per-user daily token quota.
