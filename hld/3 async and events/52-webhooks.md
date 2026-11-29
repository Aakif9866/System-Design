---
title: Webhooks
group: Async & Events
tone: structural
level: Intermediate
tagline: Push events to other companies' servers reliably: signing, retries, idempotency and delivery logs.
---
## The idea in one line
**A webhook is an HTTP callback: when something happens in your system (payment succeeded), you POST a JSON event to a URL the customer registered.**

> Instead of customers calling "is my payment done yet?" every few seconds (polling), you call them when it's done.

## Designing a webhook system (Stripe/Razorpay style)
```text
 domain event ─▶ outbox ─▶ webhook dispatcher queue ─▶ delivery workers ─▶ POST https://customer.com/hooks
                                                         │  2xx → mark delivered
                                                         └─ fail/timeout → retry with backoff (minutes → hours, ~3 days) → disable endpoint after N days
```
- **Payload**: `{ "id": "evt_123", "type": "payment.succeeded", "created": ..., "data": {...} }`.
- **Signature**: `X-Signature: t=...,v1=HMAC_SHA256(secret, timestamp + "." + body)`. Receivers verify it and reject old timestamps (replay protection).
- **At-least-once**: receivers must dedupe by event `id`.
- **Ordering is not guaranteed**: include versions/timestamps, or tell receivers to fetch the latest state via API.
- **Delivery log + manual replay** in the dashboard; per-endpoint rate limits so one slow customer doesn't block others (bulkhead: separate queues per endpoint).

## Being a good receiver
Return 2xx quickly (enqueue, process async), verify the signature, dedupe by id, and don't trust the payload blindly for money: re-fetch the object from the API if needed.

## Interview questions
<details><summary>How does a receiver know the webhook really came from you?</summary>

An HMAC signature over the raw body and a timestamp using a shared secret; the receiver recomputes and compares in constant time.

</details>
<details><summary>Why should receivers respond fast?</summary>

Senders time out after a few seconds and retry, causing duplicates; heavy work should happen asynchronously.

</details>
<details><summary>How do you stop one slow customer delaying everyone?</summary>

Separate queues/concurrency limits per endpoint and circuit breakers on failing endpoints.

</details>

## Takeaway
Outbox → queue → workers with backoff, HMAC-signed payloads, event ids for dedupe, and per-endpoint isolation.
