---
title: "Project: Idempotent Payments API with a Ledger"
group: Hands-on Projects
tone: project
level: Advanced
difficulty: Advanced
stack: TypeScript · Fastify · Postgres · Redis
kind: project
tagline: A Stripe-like API: idempotency keys, payment state machine, double-entry ledger and a mock PSP that fails on purpose.
---
## What you'll build
`POST /payments` with mandatory `Idempotency-Key`, a state machine (created → authorized → captured → refunded), a mock card processor that times out or fails randomly, a double-entry ledger, webhooks to merchants, and a reconciliation job.

## What you'll learn
[Idempotent APIs](/hld/21-idempotent-apis/) · [Payment system](/hld/70-payment-system-stripe/) · [Concurrency control](/hld/15-concurrency-control/) · [Payment gateway (LLD)](/lld/23-payment-gateway/) · [Webhooks](/hld/52-webhooks/)

## Architecture
```text
 merchant ─▶ API ─▶ idempotency store (Postgres table, unique key + request hash + saved response)
                └▶ payment service (state machine, optimistic version column)
                      ├─▶ mock PSP (random 10% timeout, 5% decline)
                      ├─▶ ledger_entries (double-entry: each txn sums to zero)
                      └─▶ outbox ─▶ webhook worker (HMAC-signed, retries)
 reconciliation job: ledger vs mock PSP "settlement file"
```

## Stack & libraries
| Concern | Library |
|---|---|
| HTTP | `fastify` |
| DB | `pg` with explicit transactions |
| Validation | `zod` |
| Money | integers in minor units (no floats); `dinero.js` optional |
| Signatures | Node `crypto` (HMAC-SHA256) |
| Tests | `vitest` + concurrency tests with `Promise.all` |
| Alternative | Go + `pgx` |

## Milestones
- [ ] Payments table with status + version; transitions validated in one function
- [ ] Idempotency table: atomic insert of key (unique) with request hash; replay saved responses
- [ ] Test: 20 concurrent identical requests produce exactly one charge
- [ ] Mock PSP with timeouts; on timeout mark `pending` and resolve via status polling
- [ ] Ledger: every capture/refund writes balanced entries; a check query proves the sum is zero
- [ ] Refunds (partial and full) with ledger entries
- [ ] Outbox + signed webhooks with retries and a merchant-side verification example
- [ ] Nightly reconciliation report listing mismatches
- [ ] Return correct status codes (201, 409 in-progress, 422 key reuse with a different body)

## Done when
Duplicate and concurrent requests never double charge, the ledger always balances, and timeouts end in a correct final state after reconciliation.

## Stretch goals
Authorize/capture split with expiry · multi-currency ledger accounts · a fraud rule engine (Chain of Responsibility).
