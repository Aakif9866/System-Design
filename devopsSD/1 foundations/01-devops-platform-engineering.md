---
title: DevOps, SRE & Platform Engineering
group: Foundations
tone: concept
level: Beginner
tagline: What DevOps system design covers, how DevOps, SRE and platform teams differ, and the map of this track.
---
## The idea in one line
**DevOps system design is designing how software gets built, shipped, run and kept healthy: the pipelines, platforms and practices around your application.**

> HLD designs the city; DevOps designs the roads, water supply, fire brigade and maintenance schedule that keep the city working every day.

## Three overlapping ideas
| | Focus | Typical outputs |
|---|---|---|
| **DevOps** (culture + practices) | teams own build → deploy → operate; automate everything; small frequent releases | CI/CD, infrastructure as code, shared on-call |
| **SRE** (Site Reliability Engineering) | reliability as an engineering problem with numbers | SLOs, error budgets, incident response, toil reduction |
| **Platform engineering** | an internal product that makes the right way the easy way | golden paths, self-service environments, internal developer portal |

## The delivery and operations loop
```text
 code → build → test → package (image) → store (registry) → deploy (staging → prod, progressive)
   ▲                                                                        │
   └──── learn ◀── incidents/postmortems ◀── alerts ◀── observe (metrics, logs, traces) ◀──┘
```

## DORA metrics (how good is delivery?)
| Metric | Elite teams |
|---|---|
| Deployment frequency | on demand, many times per day |
| Lead time for changes | < 1 day from commit to production |
| Change failure rate | low (~0–15%) |
| Time to restore service | < 1 hour |

## Roadmap of this track
Foundations (Linux, containers, 12-factor) → Delivery (CI/CD, artifacts, deployments, GitOps) → Orchestration (Kubernetes, autoscaling) → Infrastructure (Terraform, cloud networking, secrets, DR) → Reliability (observability, SLOs, incidents, chaos, cost) → Security → Case studies → Labs.

## Interview questions
<details><summary>DevOps vs SRE?</summary>

DevOps is a culture of shared ownership and automation; SRE is a concrete implementation using engineering practices and numbers (SLOs, error budgets) to manage reliability.

</details>
<details><summary>What do DORA metrics measure?</summary>

Delivery performance: how often you deploy, how fast changes reach production, how often deployments fail, and how quickly you recover.

</details>
<details><summary>What is a golden path?</summary>

A supported, pre-built way (templates, pipelines, infrastructure) to create and run a service so teams get best practices by default.

</details>

## Takeaway
Automate the path from commit to production, measure it with DORA metrics, run it with SRE practices, and package it as a platform for other teams.
