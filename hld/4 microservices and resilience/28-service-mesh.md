---
title: Service Mesh
group: Microservices & Resilience
tone: behavioral
level: Advanced
tagline: Move retries, mTLS, load balancing and observability out of service code into sidecar proxies.
source: Shrayansh · Service Mesh and its Architecture
---
## The problem
Every service needs retries, timeouts, circuit breakers, mTLS encryption, load balancing, metrics and tracing. Implementing these in each service, in each language (Java, Go, Node…), is duplicated, inconsistent work.

## The solution — sidecar proxies
```text
 ┌──────── Pod A ────────┐            ┌──────── Pod B ────────┐
 │ Order service ⇄ Envoy │ ══ mTLS ══▶│ Envoy ⇄ Payment svc   │     ← DATA PLANE
 └───────────────────────┘            └───────────────────────┘
              ▲ config, certs, routing rules ▲
              └──────── Control plane (Istiod / Linkerd) ───────┘   ← CONTROL PLANE
```
- **Data plane** — a lightweight proxy (**Envoy**, linkerd2-proxy) runs next to every service instance (the **sidecar**). All inbound/outbound traffic goes through it. The service just calls `http://payment`.
- **Control plane** — configures all proxies: routing rules, retry policies, certificates, access policies; collects telemetry.

## What you get without changing code
- **Security:** automatic **mTLS** between services, identity-based authorization ("only order-service may call payment-service").
- **Traffic management:** load balancing, retries, timeouts, circuit breaking, canary releases (5% to v2), traffic mirroring, fault injection for chaos testing.
- **Observability:** uniform metrics (latency, error rate), distributed tracing, access logs for every hop.

## API gateway vs service mesh
| API gateway | Service mesh |
|---|---|
| **north–south** traffic (outside → inside) | **east–west** traffic (service → service) |
| one edge component | proxy next to every service |
| API concerns: auth for clients, quotas, aggregation | network concerns: mTLS, retries, routing, telemetry |
They complement each other.

## Costs
Extra latency per hop (~1 ms), CPU/memory for every sidecar, operational complexity. Worth it at dozens+ of services; overkill for five. (Newer "ambient"/sidecar-less modes reduce the overhead.)

## Tools
Istio, Linkerd, Consul Connect, AWS App Mesh.

## Interview questions
<details><summary>What is a sidecar?</summary>

A helper proxy deployed next to each service instance that handles network concerns (mTLS, retries, metrics).

</details>
<details><summary>Service mesh vs API gateway?</summary>

Gateway handles north-south (external to internal) traffic; mesh handles east-west (service to service).

</details>
<details><summary>What does a mesh cost?</summary>

Extra latency per hop, CPU/memory per sidecar, and operational complexity.

</details>

## Takeaway
A service mesh makes the network smart so services can stay simple — at the cost of running a proxy beside each of them.
