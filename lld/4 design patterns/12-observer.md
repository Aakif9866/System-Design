---
title: Observer Pattern
group: Behavioral Patterns
tone: behavioral
level: Intermediate
tagline: When one object changes, automatically notify everyone who subscribed — without knowing who they are.
source: Coder Army · Lecture 12
---
## The idea in one line
**A subject keeps a list of observers and notifies all of them when its state changes.**

> YouTube: you subscribe to a channel. When a video is uploaded, every subscriber gets a notification. The channel doesn't care whether you're on mobile, email or a smart TV.

## The problem
A `Channel` that, on upload, directly calls `emailService.send()`, `pushService.send()`, `smsService.send()`… Adding a new notification type means editing `Channel`. It's tightly coupled to every receiver.

## The solution
```text
 <<interface>> Subject                <<interface>> Observer
  + attach(o) / detach(o)  ────────▶   + update()
  + notify()                                ▲
        ▲                          ┌────────┴────────┐
   YouTubeChannel             EmailSubscriber   MobileSubscriber
   (holds list<Observer*>)    (pulls data from channel in update())
```
- **Subject** — keeps observers, calls `update()` on each when state changes.
- **Observer** — reacts in its own way.
- **Push vs pull:** subject can *push* data in `update(data)`, or observers can *pull* it via a getter. Pull keeps the interface stable.

## When to use
- One-to-many dependencies: notifications, stock tickers, UI event listeners, chat rooms, cricket score apps.
- You want publishers and subscribers to evolve independently.

## Pitfalls & interview tips
- **Memory leaks:** a subscriber that forgets to `detach` keeps getting calls (or dangles). Use RAII / weak pointers.
- **Order** of notification isn't guaranteed — don't depend on it.
- At scale (HLD) this becomes **pub/sub** with a message broker like Kafka.

## Interview questions
<details><summary>Push vs pull in Observer?</summary>

Push sends the data in `update(data)`; pull just notifies and observers fetch what they need via getters. Pull keeps the interface stable.

</details>
<details><summary>What is a common memory bug with Observer?</summary>

Observers that are destroyed without detaching leave dangling pointers in the subject (the lapsed-listener problem).

</details>
<details><summary>How does Observer scale in HLD?</summary>

As publish/subscribe through a message broker (Kafka, SNS), so publishers and subscribers live in different services.

</details>

## Takeaway
Observer replaces "I call everyone I know" with "whoever cares, subscribes". Loose coupling between event source and reactions.
