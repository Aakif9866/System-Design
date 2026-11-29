---
title: Mediator Pattern — Chat Room
group: Behavioral Patterns
tone: behavioral
level: Intermediate
tagline: Objects talk through a central mediator instead of to each other — many-to-many becomes many-to-one.
source: Coder Army · Lecture 35
---
## The idea in one line
**Centralise communication between objects in a mediator so they don't hold references to each other.**

> Air traffic control: planes don't radio every other plane. They talk only to the tower, and the tower coordinates landings.

## The problem
In a group chat where every user holds a list of every other user, *n* users means *n(n−1)* connections. Adding mute, block or admin rules means editing every user.

```text
 Without mediator:  A ⇄ B, A ⇄ C, A ⇄ D, B ⇄ C, B ⇄ D, C ⇄ D   (mesh)
 With mediator:     A, B, C, D  ⇄  ChatRoom                       (star)
```

## The solution
```text
 <<interface>> ChatMediator           <<abstract>> Colleague (User)
   + join(user)                         # mediator: ChatMediator*
   + send(msg, from)  ◀───────────────  + send(msg)  → mediator->send(msg, this)
   + sendPrivate(msg, from, to)         + receive(msg, from)
        ▲
   ChatRoom (list of users, mute rules, logging)
```
- **Colleagues** know only the mediator.
- **Mediator** owns the interaction rules (broadcast, private messages, muting).

## Mediator vs Observer
Observer: one-way broadcast from a subject to subscribers. Mediator: two-way coordination; colleagues both send and receive through it. A chat room often uses both ideas.

## When to use
Chat rooms, air traffic control, UI dialogs (checkbox enables a button, dropdown filters a list), auction systems, game lobbies, workflow orchestrators.

## Pitfalls
The mediator can grow into a "god object" — keep rules focused or split mediators by concern.

## Interview questions
<details><summary>Mediator vs Observer?</summary>

Observer is one-way broadcast from a subject; Mediator coordinates two-way interactions between colleagues through a hub.

</details>
<details><summary>What risk does Mediator carry?</summary>

It can grow into a god object holding all rules; split by concern.

</details>
<details><summary>Why does Mediator reduce coupling?</summary>

Colleagues reference only the mediator instead of each other, turning an n² mesh into a star.

</details>

## Takeaway
Mediator replaces a tangled mesh of references with a hub, making interaction rules live in one place.
