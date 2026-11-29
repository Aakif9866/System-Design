---
title: Command Pattern
group: Behavioral Patterns
tone: behavioral
level: Intermediate
tagline: Turn a request into an object so you can queue it, log it, and undo it.
source: Coder Army · Lecture 15
---
## The idea in one line
**Wrap "do this action on that receiver" in a command object with `execute()` and `undo()`.**

> A smart-home remote: each button is configured with a command (Light ON, Fan OFF). The remote doesn't know how a light works — it just calls `execute()`. And it can remember the last press to undo it.

## The four roles
```text
 Client ──creates──▶ ConcreteCommand ──calls──▶ Receiver
                        ▲  (LightOnCommand)       (Light)
 Invoker ──holds──▶ <<interface>> Command
 (RemoteControl)        execute(), undo()
```
- **Receiver** — knows how to do the real work (`Light::on()`).
- **Command** — binds a receiver + action; exposes `execute()` / `undo()`.
- **Invoker** — triggers commands; doesn't know what they do (remote, button, menu item, job queue).
- **Client** — wires everything together.

## Why it's powerful
- **Undo/redo:** push executed commands on a stack, pop and call `undo()`.
- **Queues & scheduling:** commands are objects, so put them in a job queue or run them later.
- **Logging / replay:** store commands to replay after a crash.
- **Macro commands:** a command that runs a list of commands ("Movie mode": lights off + TV on).

## When to use
Text editors (undo), GUI buttons/menus, task schedulers, transactional operations, game input remapping.

## Pitfalls
- One class per action can mean many small classes.
- Undo needs enough state saved in the command to reverse the action.

## Interview questions
<details><summary>How do you implement undo with Command?</summary>

Each command stores enough state to reverse itself and implements `undo()`; executed commands go on a stack, undo pops and calls it.

</details>
<details><summary>What are the four roles in Command?</summary>

Client (wires), Invoker (triggers), Command (execute/undo), Receiver (does the actual work).

</details>
<details><summary>Command vs Memento for undo?</summary>

Command stores actions and their inverse; Memento stores snapshots of state. Commands are lighter, snapshots are simpler.

</details>

## Takeaway
Command decouples **who asks** from **who does**, and makes actions first-class objects you can store, queue and reverse.
