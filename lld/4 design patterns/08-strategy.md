---
title: Strategy Pattern
group: Behavioral Patterns
tone: behavioral
level: Intermediate
tagline: Swap an algorithm at run time by putting each variant behind a common interface.
source: Coder Army · Lecture 8
---
## The idea in one line
**Define a family of algorithms, put each in its own class, and make them interchangeable.**

> Google Maps: same source and destination, but you pick *Car*, *Bike* or *Walk*. The app doesn't change — only the route-finding strategy does.

## The problem
A `Robot` class where some robots walk, some fly, some can talk and some can't. With inheritance you get an explosion: `WalkingTalkingRobot`, `FlyingNonTalkingRobot`, … every new behaviour multiplies the classes. And shared behaviour (two robots that both fly) gets copy-pasted.

## The solution — favour composition over inheritance
Pull each varying behaviour out into its own interface. The robot **has a** walk strategy, **has a** talk strategy.

```text
 Robot ◆──▶ <<interface>> Walkable ◁── NormalWalk, NoWalk
       ◆──▶ <<interface>> Talkable ◁── NormalTalk, NoTalk
       ◆──▶ <<interface>> Flyable  ◁── NormalFly, NoFly
```
- **Context** (`Robot`) — holds a reference to a strategy and delegates to it.
- **Strategy** (`Walkable`) — the common interface.
- **Concrete strategies** — the actual algorithms.

## When to use
- Several ways to do the same thing: payment methods, sorting, pricing, route finding, compression.
- A class has a big `if/else` picking an algorithm.
- You want to change behaviour at run time (`robot.setFly(new JetFly())`).

## Pitfalls & interview tips
- Clients must know which strategy to choose — often paired with a **Factory**.
- Don't use it for one algorithm that will never change.
- Strategy vs State: in Strategy the *client* picks the algorithm; in State the *object* switches itself.

## Interview questions
<details><summary>Strategy vs State?</summary>

Same structure. In Strategy the client chooses and rarely changes the algorithm; in State the object switches its own state object as events happen.

</details>
<details><summary>Where have you seen Strategy in real code?</summary>

Payment methods, sorting comparators (`std::sort` with a comparator), pricing rules, compression formats, route planning modes.

</details>
<details><summary>Strategy vs Template Method?</summary>

Strategy swaps the whole algorithm by composition at run time; Template Method fixes the skeleton in a base class and lets subclasses fill steps (inheritance).

</details>

## Takeaway
Strategy is OCP in action: new behaviour = new class, zero edits to the context.
