---
title: Build a Notification Engine
group: Projects
tone: project
level: Advanced
tagline: Observer + Decorator + Strategy working together to send rich notifications over many channels.
source: Coder Army · Lecture 14
---
## Requirements
- Send notifications over **email, SMS, push** (more later).
- Notifications can be **decorated**: add a timestamp, a signature, a footer — in any combination.
- Multiple listeners react when a notification is published: one **logs** it, one **sends** it on every configured channel.
- Easy to add new channels and new decorations.

## Design
```text
 <<interface>> INotification  + content(): string
     ▲                      ▲
 SimpleNotification   <<abstract>> NotificationDecorator ◆──▶ INotification
                         ▲                     ▲
                   TimestampDecorator    SignatureDecorator          ← Decorator

 NotificationObservable (Subject) ── notifies ──▶ <<interface>> Observer   ← Observer
                                                   ▲              ▲
                                                 Logger   NotificationEngine
                                                                │
                                         ◆──▶ * <<interface>> NotificationStrategy   ← Strategy
                                                   ▲          ▲         ▲
                                                 Email       SMS       Push

 NotificationService «singleton» : send(notification) → observable.setNotification(...)
```

## Why each pattern
| Pattern | Problem it removes |
|---|---|
| **Decorator** | no `TimestampedSignedNotification` class explosion |
| **Observer** | publishing doesn't know who listens (logger, sender, analytics…) |
| **Strategy** | channel logic is pluggable; new channel = new class |
| **Singleton** | one central `NotificationService` entry point |

## Flow
```text
 client → NotificationService.send(n)
            → observable.set(n) → notifyAll()
                 → Logger.update()            (logs content)
                 → NotificationEngine.update() → for each strategy: strategy.send(content)
```

## HLD extension
At scale, the observable becomes a **message queue** (Kafka), each channel becomes a worker service with **retries**, and user preferences + rate limits decide which channels fire. See the HLD case studies.

## Interview questions
<details><summary>Why three patterns in one engine?</summary>

Each handles one axis of change: content (Decorator), listeners (Observer), delivery channel (Strategy).

</details>
<details><summary>How does this scale beyond one process?</summary>

The observable becomes a message queue; channels become worker services with retries and user preferences.

</details>
<details><summary>How would you add WhatsApp as a channel?</summary>

Write a new `NotificationStrategy` class and register it; nothing else changes.

</details>

## Takeaway
Three patterns, each solving one axis of change: content (Decorator), listeners (Observer), delivery (Strategy).
