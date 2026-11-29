---
title: SLOs, Error Budgets & Alerting
group: Reliability
tone: creational
level: Intermediate
tagline: Define reliability from the user's view, spend the error budget deliberately, and page only on real user pain.
---
## Vocabulary
- **SLI** (indicator): a measured ratio of good events, e.g. `requests < 300 ms and not 5xx / all requests`.
- **SLO** (objective): target for the SLI over a window: 99.9% over 30 days.
- **SLA** (agreement): a contract with consequences (credits); set looser than the SLO.
- **Error budget** = 1 − SLO: 99.9% → 0.1% → ~43 minutes of badness per 30 days.

## Choosing SLIs
Measure what users feel, as close to them as possible: availability and latency of key journeys (login, search, checkout), freshness for data pipelines, durability for storage. A handful per service, not dozens.

## Error budget policy
- Budget healthy → ship features, take risks.
- Budget burning fast → slow releases, prioritise reliability work.
- Budget exhausted → freeze risky changes until it recovers (agreed in advance with product).

## Burn-rate alerting
Page when the budget is being consumed **fast enough to matter**, not on every blip:
```text
 fast burn: 14.4× normal rate over 1 h (and 5 min) → page now (2% of monthly budget gone in an hour)
 slow burn: 6× over 6 h → page;  1× over 3 days → ticket
```
Multi-window checks avoid both alert fatigue and missed slow degradations.

## Alerting hygiene
Every page must be actionable, urgent and linked to a runbook. Alert on symptoms (user-facing SLOs), use causes (CPU, disk) for dashboards and tickets. Review noisy alerts after every on-call shift.

## Interview questions
<details><summary>Why not set a 100% SLO?</summary>

It's unachievable and blocks all change; users can't tell 99.99% from 100%, and dependencies (networks, devices) are less reliable anyway.

</details>
<details><summary>What is burn-rate alerting?</summary>

Alerting on how fast the error budget is being consumed over multiple windows, so you page for significant user impact and not for brief blips.

</details>
<details><summary>Symptom vs cause alerts?</summary>

Symptoms (errors, latency users see) deserve pages; causes (high CPU) belong on dashboards or tickets unless they reliably predict user pain.

</details>

## Takeaway
Pick user-centric SLIs, agree SLOs and an error budget policy, alert on burn rate, and keep every page actionable.
