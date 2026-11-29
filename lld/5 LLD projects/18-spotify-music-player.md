---
title: Build Spotify — Music Player
group: Projects
tone: project
level: Advanced
tagline: Playlists, play strategies and pluggable output devices — Strategy, Adapter, Factory, Facade and Singleton together.
source: Coder Army · Lecture 18
---
## Requirements
- Songs and playlists; create playlists and add songs.
- Play, pause, next, previous.
- Play modes: **sequential**, **random/shuffle**, **custom queue** ("play next").
- Output to different devices: **Bluetooth speaker**, **wired headphones**, **smart speaker** — each with its own vendor API.

## Design
```text
 MusicPlayerApplication «singleton, facade»
   ├── PlaylistManager «singleton» ◆──▶ * Playlist ◆──▶ * Song
   ├── MusicPlayerFacade
   │      ├── AudioEngine (play/pause current song)
   │      ├── DeviceManager «singleton» ──▶ IAudioOutputDevice
   │      └── StrategyManager «singleton» ──▶ PlayStrategy
   │
 <<interface>> IAudioOutputDevice ◁── BluetoothAdapter ◆──▶ BluetoothSpeakerAPI (vendor)
                                   ◁── WiredAdapter     ◆──▶ HeadphonesAPI
 DeviceFactory.create(type) → adapter                                   ← Adapter + Factory

 <<interface>> PlayStrategy ◁── SequentialStrategy, RandomStrategy, CustomQueueStrategy  ← Strategy
   + setPlaylist(p), hasNext(), next(), previous()
```

## Patterns and why
| Pattern | Problem solved |
|---|---|
| **Adapter** | each device vendor has a different API (`playSoundViaBluetooth`, `plugAndPlay`) |
| **Factory** | create the right adapter from a device type enum |
| **Strategy** | play order changes at run time without touching the player |
| **Facade** | client calls `playAllTracks()` instead of wiring engine + device + strategy |
| **Singleton** | one device manager, one playlist store |

## Random strategy detail
Shuffle should not repeat a song until all have played — keep a shuffled index list (Fisher–Yates via `std::shuffle`) instead of picking randomly each time.

## Interview questions
<details><summary>Why Adapter for output devices?</summary>

Each vendor exposes a different API; adapters make them all look like `IAudioOutputDevice`.

</details>
<details><summary>How do you shuffle without repeats?</summary>

Shuffle an index list once (Fisher–Yates / `std::shuffle`) and walk it.

</details>
<details><summary>What does the facade hide?</summary>

Wiring of device, play strategy and playlist, so the client calls `playAll()`.

</details>

## Takeaway
Two independent axes of change (device and play order) each live behind their own interface, so neither affects the other.
