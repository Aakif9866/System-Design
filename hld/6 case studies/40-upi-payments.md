---
title: System Design of UPI Payments
group: Case Studies
tone: project
level: Advanced
tagline: How a "pay ₹500 to raj@okaxis" request flows through apps, NPCI and banks — securely, idempotently and in seconds.
source: Piyush Garg · System Design of UPI Payments
---
## The actors
| Actor | Role |
|---|---|
| **Payer app / PSP** (GPay, PhonePe, Paytm) | UI, initiates requests; a Payment Service Provider bank backs it |
| **NPCI** | the central switch — routes between banks, resolves VPAs, settles |
| **Remitter bank** | payer's bank — debits the account |
| **Beneficiary bank** | payee's bank — credits the account |
| **VPA** (`name@bank`) | virtual address mapped to a real account, so account numbers aren't shared |

## A push payment, step by step
```text
 1. You enter raj@okaxis, ₹500, UPI PIN in the app
    (PIN is encrypted on device with NPCI's public key — the app never sees it)
 2. App → PSP bank → NPCI:  ReqPay { txn_id, payer VPA, payee VPA, amount, encrypted PIN }
 3. NPCI resolves raj@okaxis → Axis Bank (asks the payee PSP for account details)
 4. NPCI → Remitter bank (your bank): debit ₹500, verify PIN
       ✓ debit success
 5. NPCI → Beneficiary bank: credit ₹500
       ✓ credit success
 6. NPCI → PSPs → both apps: SUCCESS (+ SMS from banks)
 7. Banks settle net positions with each other through NPCI in batches (not per transaction)
```

## Design principles you can point at
- **Idempotency:** every transaction has a unique `txn_id`; retries of the same id never debit twice.
- **Exactly-once money movement via state machine:** `INITIATED → DEBITED → CREDITED → SUCCESS`, or `DEBITED → CREDIT_FAILED → REVERSED`. Every state change is logged durably.
- **Timeouts & reconciliation:** if the credit response times out, the status is **pending/deemed**; a **reconciliation** job checks with banks and either completes or auto-reverses the debit. Users see "money will be refunded in 48h" — that's this process.
- **Security:** device binding (SIM + device id), encrypted PIN with NPCI keys, signed messages between parties, 2FA (device + PIN).
- **Collect requests (pull):** payee sends a request; payer approves with PIN — same flow after approval.
- **Scale:** UPI handles 15+ billion transactions/month; NPCI switch is horizontally scaled and multi-data-centre; banks' core systems are often the bottleneck → NPCI enforces timeouts and per-bank throttling.

## LLD link
The *Payment Gateway* LLD project (template method + retry proxy) is the inside of one PSP; this is the network between them.

## Interview questions
<details><summary>How does UPI avoid double debits?</summary>

Every transaction has a unique ID and moves through a logged state machine; retries with the same ID are idempotent.

</details>
<details><summary>What happens when a credit times out after a debit?</summary>

The transaction is marked pending; reconciliation completes it or reverses the debit automatically.

</details>
<details><summary>What is a VPA?</summary>

A virtual payment address (name@bank) mapped to a real account, so account numbers aren't shared.

</details>

## Takeaway
UPI = a central switch routing signed, idempotent requests between banks, with a strict transaction state machine and reconciliation for the failures that inevitably happen.
