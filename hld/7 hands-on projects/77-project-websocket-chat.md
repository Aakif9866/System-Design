---
title: "Project: Real-Time Chat with WebSockets"
group: Hands-on Projects
tone: project
level: Intermediate
difficulty: Intermediate
stack: TypeScript · ws/Socket.IO · Redis · Postgres
kind: project
tagline: Rooms, presence, delivery receipts and horizontal scaling of WebSocket servers via Redis pub/sub.
---
## What you'll build
A WhatsApp-lite: rooms, 1:1 messages, online presence, typing indicators, sent/delivered/read receipts and message history, running on several WebSocket servers.

## What you'll learn
[WhatsApp design](/hld/38-whatsapp-chat/) · [WebSockets at scale](/hld/53-websockets-at-scale/) · [Idempotency](/hld/21-idempotent-apis/) · [Network protocols](/hld/02-network-protocols/)

## Architecture
```text
 browsers ═ ws ═▶ Nginx (ip-hash for fallback) ─▶ ws-1, ws-2, ws-3
                                              │  publish/subscribe room:{id}, user:{id}
                                              ▼
                                     Redis pub/sub + presence (SET user:{id}:online EX 30)
                                     Postgres: messages(id uuid client-generated, room, sender, body, created_at)
```

## Stack & libraries
| Concern | Library |
|---|---|
| WebSocket server | `ws` (or `socket.io` with the Redis adapter) |
| Pub/sub + presence | `ioredis` |
| DB | `drizzle-orm` + Postgres |
| Frontend | Next.js or Vite + React |
| Auth | JWT (`jose`) checked on connection |
| Load test | `k6` WebSocket module or `artillery` |
| Alternative | Go `gorilla/websocket` / Elixir Phoenix Channels |

## Milestones
- [ ] Single-server WebSocket chat with rooms and JWT auth on connect
- [ ] Persist messages with client-generated ids (retries don't duplicate)
- [ ] Run 3 servers; route messages across them with Redis pub/sub
- [ ] Presence with heartbeats and TTL keys; online list per room
- [ ] Typing indicators (ephemeral, never persisted)
- [ ] Delivered and read receipts with per-message status updates
- [ ] Reconnect with backoff + jitter; fetch messages since last seen id
- [ ] History pagination with cursors
- [ ] Load test 5,000 concurrent connections; restart one server and watch reconnections

## Done when
Users on different servers chat in real time, receipts work, and restarting a server causes only brief reconnects with no lost messages.

## Stretch goals
Group fan-out via Kafka · push notifications for offline users · end-to-end encryption with libsodium.
