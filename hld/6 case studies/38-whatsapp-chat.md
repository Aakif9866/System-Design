---
title: Design WhatsApp — Chat Application
group: Case Studies
tone: project
level: Advanced
tagline: Real-time 1:1 and group messaging with delivery receipts, offline delivery and presence at billions-of-messages scale.
source: Shrayansh · WhatsApp System Design
---
## Requirements
**Functional:** 1:1 chat, group chat (≤ 1024 members), sent/delivered/read receipts, online/last-seen, media sharing, offline message delivery, push notifications.
**Non-functional:** real-time (< 200 ms), messages never lost, ordered per chat, highly available, end-to-end encrypted.

## Estimation
2 B users, 100 B messages/day → **~1.2 M messages/s** average. 100 bytes each → 10 TB/day of text. Hundreds of millions of concurrent **persistent connections** → each chat server holds ~100k–1M connections.

## High-level design
```text
 Phone ══ WebSocket ══▶ Chat server (stateful: holds connections)
                            │
          ┌─────────────────┼────────────────────────┬──────────────────────┐
   Session service      Message service          Group service           Presence service
   (Redis: user→server)  (Cassandra/HBase:         (group → members)      (Redis: last-seen, TTL heartbeats)
                          messages by chat_id+time)
          │                  │
          │              Kafka ──▶ push notification service (APNs/FCM) for offline users
          │                   ──▶ media service: upload to S3 + CDN, send URL in message
```

## Sending a 1:1 message (sequence)
```text
 A → ChatServer1: send(msg_id, to=B, text)
 ChatServer1: persist message (status=SENT) → ack to A  ✓
 Session service: B is on ChatServer7?
   online  → forward to ChatServer7 → push over B's WebSocket → B acks → status=DELIVERED ✓✓ → notify A
   offline → store in B's pending queue + push notification; deliver when B reconnects
 B opens chat → READ receipt → A sees blue ✓✓
```
- **Client-generated `msg_id`** → retries are idempotent (no duplicates).
- **Ordering** — per-chat sequence numbers / timestamps; Cassandra partition key `chat_id`, clustering key `msg_seq`.

## Group messages
Look up members (cached), fan out: for each member → their chat server or offline queue. For very large groups/channels, fan out asynchronously through Kafka.

## Key design choices
- **WebSocket** for bi-directional real-time; heartbeats detect dead connections.
- **Chat servers are stateful** (connections) → a **session service** maps user → server; if a server dies, clients reconnect elsewhere (via LB) and re-register.
- **Wide-column DB** (Cassandra/HBase) for write-heavy, time-ordered messages; WhatsApp historically deletes delivered messages from servers.
- **E2E encryption** (Signal protocol): servers only relay ciphertext.
- **Last seen / presence** — heartbeat updates in Redis with TTL; publish changes only to contacts who are online and subscribed.

## Interview questions
<details><summary>How does a message reach a user on another chat server?</summary>

A session service maps user → chat server; the message is forwarded there and pushed over the user's WebSocket.

</details>
<details><summary>How do you prevent duplicate messages on retry?</summary>

Client-generated message IDs make sends idempotent.

</details>
<details><summary>What database fits chat history?</summary>

A wide-column store (Cassandra/HBase) partitioned by chat_id and clustered by time/sequence.

</details>

## Takeaway
Persistent connections + a session registry for routing, durable store-and-forward for offline users, idempotent message ids, and per-chat ordering.
