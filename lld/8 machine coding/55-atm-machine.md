---
title: ATM Machine
group: Machine Coding
tone: project
level: Intermediate
tagline: Card, PIN, balance, withdrawal: a State-pattern machine with a chain-of-responsibility cash dispenser.
---
## Requirements
- Insert card → enter PIN (3 attempts, then card retained) → choose operation (balance, withdraw) → eject card.
- Withdraw only if the account has funds **and** the ATM can make the amount from its notes.
- Each operation is valid only in certain states.

## Design
```text
 ATM (context) ── state ──▶ <<interface>> ATMState  insertCard / enterPin / withdraw / eject
                               ▲            ▲              ▲
                            Idle      HasCard (PIN)   Authenticated
 ATM ── CashDispenser chain: 2000 → 500 → 100                     ← Chain of Responsibility
 ATM ── BankService (interface): verifyPin, balance, debit         ← DIP (real bank via network)
```
This combines two patterns you already know: **State** (lecture 32) and **Chain of Responsibility** (lecture 22).

## Important correctness rule
Check the dispenser **can** make the amount before debiting, and debit before dispensing. If dispensing fails after the debit, reverse it. Money must never be lost on either side.

## Interview questions
<details><summary>Why the State pattern here?</summary>

Every operation's behaviour depends on state (withdraw before PIN must be rejected). States remove a giant switch in every method.

</details>
<details><summary>What if the network to the bank fails mid-withdrawal?</summary>

Don't dispense without a confirmed debit; if the debit status is unknown, log it for reconciliation and reverse automatically, similar to UPI's deemed transactions.

</details>
<details><summary>Why plan the notes before dispensing?</summary>

So you never hand out part of the cash and then discover the rest can't be made.

</details>

## Takeaway
State for the session flow, a chain for the notes, and a strict plan → debit → dispense order for money safety.
