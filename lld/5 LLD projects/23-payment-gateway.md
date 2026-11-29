---
title: Build a Payment Gateway
group: Projects
tone: project
level: Advanced
tagline: A Razorpay-style gateway with a fixed payment flow, pluggable banks, retries and a proxy in front.
source: Coder Army · Lecture 23
---
## Requirements
- Merchants call one API to charge a customer.
- Route to different bank/processors (Paytm, Razorpay, …) — easy to add more.
- Every payment follows the same steps: **validate → initiate → confirm**.
- **Retry** failed payments with a configurable policy.

## Design
```text
 PaymentController «singleton» ── handlePayment(gatewayType, request)
        │
        ▼
 GatewayFactory «singleton» ── create(type) → PaymentGatewayProxy(realGateway, retries)   ← Factory
        │
 <<abstract>> PaymentGateway (Template Method)
   + processPayment(req) final:  validate() → initiate() → confirm()
   # validate() = 0, initiate() = 0, confirm() = 0
        ▲                 ▲                    ▲
 PaytmGateway      RazorpayGateway      PaymentGatewayProxy (wraps one, adds retry)    ← Proxy
        │                 │
        └──── BankingSystem (interface) ◁── PaytmBankingSystem, RazorpayBankingSystem   ← Strategy
```

## Patterns and why
| Pattern | Use |
|---|---|
| **Template Method** | the payment *flow* never changes; steps vary per gateway |
| **Strategy** | the banking system behind a gateway is swappable |
| **Proxy** | adds retry (could add logging, rate limiting) without touching gateways |
| **Factory** | `GatewayFactory` hides construction + proxy wiring |
| **Singleton** | one controller and one factory |

## Retry policy
Linear retry (fixed count) is shown. In production use **exponential backoff with jitter** and an **idempotency key** so a retried charge is never applied twice — see the HLD topics *Idempotent APIs* and *Retry & Circuit Breaker*.

## Interview questions
<details><summary>Why Template Method for gateways?</summary>

The flow (validate → initiate → confirm) is fixed; only steps differ per provider.

</details>
<details><summary>What does the proxy add?</summary>

Retry (and could add logging or rate limits) without modifying any gateway.

</details>
<details><summary>How do you make retries safe for money?</summary>

Idempotency keys so a retried charge is applied once.

</details>

## Takeaway
Template Method fixes the flow; Proxy adds cross-cutting concerns; Strategy and Factory keep the system open for new providers.
