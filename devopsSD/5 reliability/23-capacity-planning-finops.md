---
title: Capacity Planning & FinOps
group: Reliability
tone: creational
level: Intermediate
tagline: Have enough capacity for peaks without wasting money: forecasting, load testing, right-sizing and cost allocation.
---
## Capacity planning loop
1. **Measure** current usage and headroom per service (CPU, memory, connections, throughput).
2. **Forecast** demand: organic growth + known events (sales, launches, festivals, match days).
3. **Load test** to find each service's limit and the first bottleneck (often the database).
4. **Plan** headroom (e.g. survive peak with one AZ down), scaling policies and pre-scaling for events.
5. Review quarterly and after every big event.

## FinOps: cloud cost as an engineering metric
| Practice | Effect |
|---|---|
| **Tagging / cost allocation** by team, service, environment | everyone sees their own spend |
| **Right-sizing** instances and Kubernetes requests | often 20–40% savings |
| Autoscaling + scale-to-zero for non-prod | pay for what's used |
| **Commitments** (reserved instances, savings plans) for steady baseline | large discounts |
| **Spot/preemptible** for batch, CI and fault-tolerant workers | up to ~70–90% off |
| Storage lifecycle policies, log retention limits | shrink silent growth |
| Watch data transfer (NAT, cross-AZ, egress) | common hidden cost |

## Unit economics
Track **cost per request / per order / per active user**. Absolute spend rising is fine if unit cost falls as you grow.

## Interview questions
<details><summary>How would you prepare for a 10× flash-sale spike?</summary>

Forecast load, load-test to find bottlenecks, pre-scale stateless tiers and databases, add caching and queues, enable rate limiting/waiting rooms, freeze risky deploys, and staff on-call.

</details>
<details><summary>Where do cloud bills usually leak?</summary>

Over-provisioned instances and requests, idle non-prod environments, data transfer (NAT, cross-AZ, egress), unbounded logs/metrics, and forgotten resources.

</details>
<details><summary>Why track unit cost?</summary>

It shows efficiency independent of growth: cost per order should stay flat or fall as volume grows.

</details>

## Takeaway
Forecast, load-test, keep failure-tolerant headroom, and treat cost like latency: allocated, measured per unit, and continuously optimised.
