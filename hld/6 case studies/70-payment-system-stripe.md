---
title: Design a Payment System (Stripe-style)
group: Case Studies
tone: project
level: Advanced
tagline: Charge cards safely: idempotent APIs, a payment state machine, double-entry ledger, PSP integration and reconciliation.
kind: case-study
---
## Requirements
Merchants create payments (authorize/capture), refunds and payouts. **Correctness over everything**: never lose money, never double charge, full audit trail. Integrate card networks/PSPs and notify merchants via webhooks.

## Architecture
```text
 Merchant ─▶ API (Idempotency-Key required on POST) ─▶ Payment service
                     │        state machine: CREATED → AUTHORIZED → CAPTURED → (REFUNDED)
                     │                                └─▶ FAILED / CANCELED
                     ├─▶ Risk/fraud check (sync, low latency)
                     ├─▶ PSP adapter (Adapter pattern per acquirer/network) ── retries with same idempotency key
                     ├─▶ Ledger service (double-entry, append-only)  ─ Postgres, strong consistency
                     └─▶ outbox ─▶ Kafka ─▶ webhooks to merchant, analytics, payouts
 Daily reconciliation: our ledger vs PSP settlement files → mismatches → ops queue
```

## Deep dives
- **Idempotency** at every boundary: merchant → us (Idempotency-Key), us → PSP (our payment id as their idempotency key), Kafka consumers (dedupe by event id).
- **Double-entry ledger**: every movement is two rows that sum to zero (debit customer receivable, credit merchant balance). Balances are derived, never edited; corrections are new entries. This makes money "conserved" by construction.
- **Unknown outcomes**: a PSP call times out → the state is `PENDING`; a poller/reconciliation asks the PSP for the result instead of retrying blindly.
- **PCI scope**: card numbers go to a tokenisation vault; the rest of the system sees only tokens.
- **Amounts** as integers in minor units with currency codes; never floats.

## Interview questions
<details><summary>Why a double-entry ledger?</summary>

Every transaction balances to zero, giving built-in consistency checks, a complete audit trail and derived (not mutable) balances.

</details>
<details><summary>What do you do when the PSP times out?</summary>

Mark the payment pending and query the PSP (or wait for its webhook/settlement file) before retrying, using the same idempotency key if you do retry.

</details>
<details><summary>Why reconcile daily?</summary>

External systems can disagree (lost webhooks, partial failures); reconciliation detects and fixes drift between your ledger and the money that actually moved.

</details>

## Takeaway
Idempotency everywhere, an explicit payment state machine, an append-only double-entry ledger, and reconciliation as the safety net.
