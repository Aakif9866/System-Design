---
title: Design an AI Customer Support Agent
group: Case Studies
tone: project
level: Advanced
tagline: Answer from the knowledge base, act on orders with guarded tools, and hand off to humans gracefully.
kind: case-study
---
## Requirements
Resolve common support requests (order status, refunds within policy, account questions) over chat/email, 24×7, in several languages; hand off to humans with full context; never take unauthorised actions.

## Architecture
```text
 channels (web chat, WhatsApp, email) ─▶ conversation service ─▶ support agent
     tools (scoped to the verified customer):
       search_kb (RAG over help centre + policies)
       get_order(order_id)        ← read-only
       issue_refund(order_id, amount) ← policy checks in code + human approval above ₹2,000
       create_ticket / handoff_to_human(summary)
     guardrails: identity verification before account actions, PII redaction in logs
 ─▶ human agent console: transcript + agent summary + suggested reply
 analytics: resolution rate, CSAT, escalation reasons → eval set
```

## Key decisions
- **Policies in code, not only in prompts**: the refund tool itself enforces limits and eligibility; the model can't talk its way around them.
- **Authentication**: verify the customer (OTP, logged-in session) before any account tool; tools receive the verified customer id from the session, not from the model.
- **Handoff triggers**: low confidence, angry sentiment, repeated failure, legal/safety topics, explicit request. Handoff includes a summary so customers don't repeat themselves.
- **Evals** from real tickets: correct policy application, resolution, tone; red-team for refund abuse and prompt injection via email content.
- **Metrics**: automated resolution rate, CSAT, false resolutions (reopened tickets), cost per resolved ticket.

## Interview questions
<details><summary>How do you stop the bot from issuing refunds it shouldn't?</summary>

Enforce eligibility and limits inside the tool code, use the verified customer identity from the session, and require human approval above thresholds.

</details>
<details><summary>When should the bot hand off?</summary>

On low confidence, repeated failures, strong negative sentiment, sensitive topics, or when the customer asks, passing a summary to the human.

</details>
<details><summary>How do you measure success beyond "tickets closed"?</summary>

CSAT, reopen rate (false resolutions), escalation quality, and cost per correctly resolved ticket.

</details>

## Takeaway
RAG for answers, narrowly scoped tools with policy enforced in code, verified identity, smooth human handoff, and evals built from real tickets.
