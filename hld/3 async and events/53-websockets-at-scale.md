---
title: WebSockets at Scale
group: Async & Events
tone: structural
level: Advanced
tagline: Millions of persistent connections: connection servers, routing messages to the right box, and surviving deploys.
---
## Why it's different from HTTP
HTTP servers are stateless: any request, any server. A WebSocket server **holds a long-lived connection**, so the server that owns a user's socket is the only one that can push to them. Scaling means routing messages to that server.

## Architecture
```text
 clients ═══ WebSocket ═══▶ L4/L7 LB ─▶ connection servers (gateway tier, ~100k–1M sockets each)
                                              │ register: user → server (Redis)
                                              │ subscribe to user/room channels
 backend services ── publish(message, to=user/room) ─▶ pub/sub (Redis / NATS / Kafka) ─▶ owning connection server ─▶ socket
```
- **Connection registry**: `user:42 → ws-node-7` (with TTL refreshed by heartbeats).
- **Pub/sub fan-out**: servers subscribe to channels for the users/rooms they host; backends publish without knowing which server.
- **Heartbeats (ping/pong)** detect dead connections; clients **reconnect with exponential backoff + jitter** and resume from a last-seen message id.

## Hard parts
- **Deploys / server death**: every connection on that box drops at once → thundering reconnect herd. Drain gradually (close connections over minutes), jitter reconnects.
- **Fan-out to big rooms**: a 100k-member channel = 100k sends; push through pub/sub per server, batch, and drop to "notify + fetch" for huge audiences.
- **Back-pressure**: slow clients accumulate buffers → cap per-connection queues and drop/disconnect.
- **File descriptors, memory per connection, kernel tuning** (ulimit, epoll) matter at this scale.
- **Sticky sessions** are only needed if you fall back to long polling.

## Alternatives
**Server-Sent Events** for one-way server → client streams (simpler, works over HTTP/2); **long polling** as a fallback; managed services (Pusher, Ably, AWS API Gateway WebSockets).

## Interview questions
<details><summary>How does a backend send a message to a user connected to another server?</summary>

Look up (or publish to) the user's channel; the connection server that holds the socket receives it via pub/sub and pushes it.

</details>
<details><summary>What happens when a connection server restarts?</summary>

Its clients reconnect (with jittered backoff) to other servers, re-register, and fetch messages missed since their last acknowledged id.

</details>
<details><summary>When would you choose SSE over WebSockets?</summary>

When updates only flow server → client (live scores, notifications, LLM token streaming).

</details>

## Takeaway
Separate a stateful connection tier, route via a registry or pub/sub, heartbeat and reconnect with jitter, and protect against slow clients.
