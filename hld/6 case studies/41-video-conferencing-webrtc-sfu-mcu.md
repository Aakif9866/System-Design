---
title: Multi-Party Video Calls — WebRTC vs SFU vs MCU
group: Case Studies
tone: project
level: Advanced
tagline: Why mesh calls break past ~4 people, and how Zoom/Meet scale with forwarding or mixing servers.
source: Piyush Garg · System Design Behind Multi-Conference Video Calls
---
## WebRTC basics (recap)
Browser-native, peer-to-peer, UDP-based real-time audio/video. Needs:
- **Signalling server** (WebSocket) — exchange session descriptions (SDP: codecs, resolution) and network candidates.
- **STUN** — "what's my public IP:port?" for NAT traversal.
- **TURN** — relay server when a direct path is impossible (~10–20% of calls).

## Option 1 — Mesh (pure P2P)
```text
    A ⇄ B
    ⇅ ✕ ⇅        each participant sends its stream to every other participant
    C ⇄ D        uploads per person = n − 1
```
- ✅ No media servers, lowest latency, end-to-end encrypted by default.
- ❌ Upload and CPU grow linearly: in a 10-person call you encode/send 9 streams. Practical limit ≈ **4–6 people**.

## Option 2 — MCU (Multipoint Control Unit)
```text
 A ─▶┐                 ┌─▶ A   server DECODES every stream, MIXES them into one
 B ─▶┤   MCU (mix)     ├─▶ B   composite video (grid) + mixed audio, RE-ENCODES,
 C ─▶┘                 └─▶ C   sends ONE stream to each participant
```
- ✅ Each client sends 1 and receives 1 stream → works on weak devices/networks, easy recording/broadcast.
- ❌ Very CPU-heavy servers (decode + compose + encode), added latency, fixed layout, expensive to scale.

## Option 3 — SFU (Selective Forwarding Unit) — what Zoom, Meet, Teams, Discord use
```text
 A ─▶┐                 ┌─▶ A gets B, C
 B ─▶┤  SFU (forward)  ├─▶ B gets A, C     server just ROUTES packets, no decoding
 C ─▶┘                 └─▶ C gets A, B
```
- Each client uploads **1** stream (or a few quality layers) and downloads n − 1.
- **Simulcast / SVC:** the client uploads low/medium/high layers; the SFU forwards high quality for the active speaker, thumbnails for others, low for weak networks.
- ✅ Cheap servers (forwarding only), low latency, flexible client layouts.
- ❌ Download still grows with participants → show only the active speaker + a page of visible tiles.

| | Mesh | MCU | SFU |
|---|---|---|---|
| Client upload | n−1 | 1 | 1 (+ layers) |
| Client download | n−1 | 1 | ≤ n−1 (selective) |
| Server cost | none | very high | low/medium |
| Latency | lowest | highest | low |
| Good for | 1:1, tiny calls | low-power devices, legacy | most group calls |

## Scaling SFUs
Assign a meeting to an SFU in the nearest region; **cascade** SFUs across regions for global meetings; for webinars with 10k viewers, feed the call into a live-streaming pipeline (HLS via CDN).

## Interview questions
<details><summary>Why does mesh break down beyond ~5 people?</summary>

Each participant uploads n−1 streams; upload bandwidth and CPU grow linearly.

</details>
<details><summary>SFU vs MCU?</summary>

An SFU forwards streams without decoding (cheap, low latency); an MCU decodes, mixes and re-encodes one stream per client (expensive).

</details>
<details><summary>What is simulcast?</summary>

The sender uploads several quality layers; the SFU forwards the right layer to each receiver.

</details>

## Takeaway
Mesh for 1:1, SFU for groups (with simulcast), MCU only when clients must receive a single mixed stream.
