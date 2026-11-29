---
title: Streaming Responses (SSE)
group: Serving
tone: structural
level: Intermediate
tagline: Show tokens as they're generated: server-sent events end to end, cancellation, proxies and partial output handling.
---
## Why stream
A 600-token answer can take 5–10 seconds. Streaming shows the first words in under a second, making the same latency feel fast, and lets users stop early (saving tokens).

## The pipeline
```text
 browser ── fetch/EventSource ──▶ your API (Next.js route / FastAPI) ── streaming request ──▶ LLM provider
         ◀── text/event-stream ──           ◀── token deltas (SSE) ──
 event: delta   data: {"text":"Consistent hashing places"}
 event: delta   data: {"text":" servers on a ring"}
 event: done    data: {"usage":{"input_tokens":812,"output_tokens":214}}
```
- **SSE** (server-sent events) fits perfectly: one-way server → client over HTTP, auto-reconnect, works through most infrastructure. WebSockets only if you need bidirectional real-time anyway.
- SDKs expose streaming helpers (iterate events, or get the final message when done); use them instead of hand-parsing.

## Engineering details
- **Disable buffering** in proxies (`X-Accel-Buffering: no` for Nginx, no compression buffering) or tokens arrive in one lump.
- **Timeouts**: long generations exceed default 30–60 s proxy timeouts; raise them or send keep-alive comments.
- **Cancellation**: when the user clicks stop or closes the tab, abort the upstream request to stop paying for tokens.
- **Partial structured output**: if streaming JSON or tool arguments, parse incrementally and validate the final object.
- **Persist the final message** (and usage) after completion; if the stream breaks, store what you have and mark it incomplete.
- Render markdown progressively without flicker (buffer to the end of a token/line).

## Interview questions
<details><summary>Why SSE rather than WebSockets for LLM output?</summary>

Output flows one way; SSE is plain HTTP, simpler to deploy, cache-proxy friendly, and reconnects automatically.

</details>
<details><summary>Tokens arrive all at once at the end. Why?</summary>

A proxy, CDN or compression layer is buffering the response; disable buffering for the streaming route.

</details>
<details><summary>Why propagate client cancellation upstream?</summary>

Otherwise the model keeps generating (and billing) tokens nobody will read.

</details>

## Takeaway
Stream with SSE end to end, turn off buffering, handle long timeouts, cancel upstream on stop, and persist the final message with usage.
