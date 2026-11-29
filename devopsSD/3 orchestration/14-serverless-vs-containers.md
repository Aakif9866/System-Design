---
title: Serverless vs Containers vs VMs
group: Orchestration
tone: behavioral
level: Intermediate
tagline: Choosing the compute model: functions, managed containers, Kubernetes or VMs, by workload shape, cost and control.
---
## The spectrum
| Model | You manage | Scaling | Billing | Examples |
|---|---|---|---|---|
| VMs | OS, runtime, scaling | autoscaling groups | per hour | EC2, Compute Engine |
| Kubernetes | cluster, manifests | HPA + node autoscaling | nodes (per hour) | EKS, GKE, AKS |
| Managed containers | container image | automatic, to zero | per request/second | Cloud Run, App Runner, Fly.io, Railway |
| Functions (FaaS) | code only | per request, to zero | per invocation + duration | Lambda, Cloud Functions, Vercel Functions |
| Edge functions | small code | global | per request | Cloudflare Workers, Vercel Edge |

## When serverless shines
Spiky or low traffic (pay nothing when idle), event processing (S3 upload → function), APIs with modest latency needs, small teams without ops capacity, cron jobs.

## When containers/Kubernetes shine
Steady high traffic (cheaper per request at high utilisation), long-running processes (WebSockets, workers, streaming), custom runtimes or GPUs, strict latency (no cold starts), many services sharing a platform.

## Serverless gotchas
Cold starts (100 ms–seconds), execution time limits, connection storms to databases (use a pooler like PgBouncer / RDS Proxy / serverless drivers), vendor lock-in, harder local testing, surprise bills from runaway loops.

## Interview questions
<details><summary>When is Lambda cheaper than a container?</summary>

At low or spiky utilisation; at sustained high traffic, always-on containers usually cost less per request.

</details>
<details><summary>Why do serverless functions overload databases?</summary>

Each concurrent invocation may open its own connection; thousands of instances exhaust database connection limits. Use a connection pooler or HTTP-based drivers.

</details>
<details><summary>What's a good fit for edge functions?</summary>

Lightweight, latency-sensitive logic close to users: redirects, auth checks, A/B routing, personalised headers.

</details>

## Takeaway
Pick compute by workload shape: functions for spiky event-driven work, managed containers for simple services, Kubernetes for many long-running services at scale.
