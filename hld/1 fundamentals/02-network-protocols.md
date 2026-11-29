---
title: Network Protocols — Client-Server, P2P, HTTP, WebSocket, WebRTC
group: Fundamentals
tone: concept
level: Beginner
tagline: How machines talk — and which protocol to pick for APIs, chat, streaming and video calls.
source: Shrayansh · Network Protocols
---
## Communication models
| Model | How it works | Examples |
|---|---|---|
| **Client–Server** | clients request, a central server responds | websites, APIs, WhatsApp server |
| **Peer-to-Peer (P2P)** | peers talk directly, each is client *and* server | BitTorrent, WebRTC video calls, blockchain |

## The layers you need to know
```text
 Application   HTTP, HTTPS, WebSocket, FTP, SMTP, gRPC, WebRTC
 Transport     TCP (reliable, ordered)  |  UDP (fast, no guarantees)
 Network       IP (addressing + routing)
```

### TCP vs UDP
| TCP | UDP |
|---|---|
| connection (3-way handshake: SYN, SYN-ACK, ACK) | connectionless |
| guaranteed delivery + order, retransmits | packets may drop or reorder |
| slower, more overhead | very fast, tiny overhead |
| web, email, file transfer, DB connections | video calls, live streaming, gaming, DNS |

## HTTP — request/response
- Client opens a connection, sends a request (`GET /users/1`), server responds, done. **Stateless** — each request carries everything needed (cookies/tokens).
- HTTP/1.1 keep-alive, HTTP/2 multiplexing (many requests on one connection), HTTP/3 over QUIC (UDP-based).
- Problem: the server can't push data to the client on its own.

## Getting real-time updates
| Technique | How | Use |
|---|---|---|
| Short polling | client asks every N seconds | simple, wasteful |
| Long polling | server holds request until data arrives | fallback for old clients |
| Server-Sent Events | one-way server → client stream over HTTP | live scores, notifications |
| **WebSocket** | upgrade HTTP to a persistent **full-duplex** TCP connection | chat, trading apps, multiplayer games |

## WebRTC — browser-to-browser
- Peer-to-peer audio/video/data over **UDP**, low latency.
- Needs a **signalling server** (often over WebSocket) to exchange connection info, **STUN** to discover your public IP, and **TURN** to relay when direct connection fails (strict NATs).
- See the case study *Video Conferencing: WebRTC vs SFU vs MCU*.

## Choosing quickly
REST APIs → HTTP. Chat/live collaboration → WebSocket. 1:1 video call → WebRTC. Internal microservice calls → gRPC (HTTP/2 + protobuf).

## Interview questions
<details><summary>TCP vs UDP: when would you pick UDP?</summary>

When low latency matters more than every packet arriving: video calls, live streaming, games, DNS.

</details>
<details><summary>WebSocket vs long polling?</summary>

WebSocket keeps one full-duplex connection open; long polling repeats HTTP requests the server holds open. WebSocket has far lower overhead for frequent messages.

</details>
<details><summary>Why does WebRTC need a server at all?</summary>

For signalling (exchanging session descriptions), STUN to discover public addresses, and TURN to relay when peers can't connect directly.

</details>

## Takeaway
Pick TCP for correctness, UDP for speed; HTTP for request/response, WebSocket for two-way real time, WebRTC for peer media.
