---
title: Idempotent POST APIs — Handling Duplicate Requests
group: Async & Events
tone: structural
level: Intermediate
tagline: Make retries safe so a double-click or network retry never charges the customer twice.
source: Shrayansh · Design Idempotent POST API
---
## The idea in one line
**An operation is idempotent if doing it once or many times has the same effect.**

## Which HTTP methods are idempotent?
| Method | Idempotent? | Why |
|---|---|---|
| GET, HEAD | ✅ | read only |
| PUT | ✅ | "set resource to X" — repeating gives the same result |
| DELETE | ✅ | deleting twice leaves it deleted |
| **POST** | ❌ | "create a new one" — repeating creates duplicates |
| PATCH | depends | `set name=x` yes, `increment count` no |

## Why duplicates happen
User double-clicks "Pay". Mobile network drops the response → app retries. Load balancer / gateway retries on timeout. Queue redelivers (at-least-once). The server can't tell a retry from a new request — unless the client says so.

## Idempotency key flow
```text
 Client generates key = UUID once per logical operation
 POST /payments   Idempotency-Key: 7f3c...   {amount: 500}

 Server:
  1. look up key in store (Redis/DB)
     ├─ not found   → INSERT key with status=IN_PROGRESS (atomic: SETNX / unique constraint)
     │               process payment → save response → status=COMPLETED → return 201
     ├─ IN_PROGRESS → return 409 / 429 "still processing" (a concurrent duplicate)
     └─ COMPLETED   → return the SAVED response (don't process again)
  2. keys expire after e.g. 24 h
```
**Critical details:**
- The "check + insert" must be **atomic** (unique index or Redis `SET NX`), or two concurrent duplicates both pass the check.
- Store the **request hash** too: same key with a different body → reject (400/422).
- In a distributed setup, the key store must be shared by all servers.

## Where you see it
Stripe and Razorpay APIs (`Idempotency-Key` header), payment and order creation, Kafka idempotent producers, message consumers deduplicating by message id.

## Interview questions
<details><summary>Which HTTP methods are idempotent?</summary>

GET, PUT, DELETE (and HEAD/OPTIONS). POST is not.

</details>
<details><summary>Why must the idempotency check be atomic?</summary>

Otherwise two concurrent duplicates both see 'not seen' and both process.

</details>
<details><summary>What do you store per idempotency key?</summary>

Status, a request hash (to reject reuse with a different body), and the saved response to replay.

</details>

## Takeaway
Client sends a unique key; server atomically records it and replays the stored response for duplicates. Retries become safe.
