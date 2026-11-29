---
title: API Gateway
group: Microservices & Resilience
tone: behavioral
level: Intermediate
tagline: One front door for all clients — routing, auth, rate limiting, aggregation and protocol translation.
source: Shrayansh · API Gateway and Microservices Architecture
---
## The problem
A mobile app calling 12 microservices directly must know every address, handle auth with each, make many round trips over slow networks, and breaks whenever services are split or renamed.

## The solution
```text
 Mobile ┐                      ┌──▶ User service
 Web    ┼──▶  API Gateway  ────┼──▶ Order service
 Partner┘   (one public URL)   ├──▶ Payment service
                               └──▶ Catalog service
```

## Responsibilities
- **Routing** — `/orders/*` → Order service (with service discovery).
- **Authentication** — validate JWT/OAuth tokens once at the edge; pass user identity downstream.
- **Rate limiting & quotas** per client/API key.
- **Request aggregation** — one call `/home` fans out to user + recommendations + cart and merges results.
- **Protocol translation** — REST/HTTP outside, gRPC inside; WebSocket handling.
- **SSL termination, caching, compression, logging, metrics, tracing headers.**
- **Canary / A-B routing** — send 5% of traffic to v2.

## Gateway vs load balancer vs reverse proxy
A reverse proxy forwards; a load balancer forwards **and distributes**; an API gateway forwards, distributes **and applies API-level policies** (auth, quotas, aggregation).

## Backend for Frontend (BFF)
Mobile needs small payloads; web needs rich ones. Instead of one bloated gateway, run a **gateway per client type**, each owned by that frontend team.

## Pitfalls
- **Single point of failure** → run multiple instances behind a load balancer.
- **Bottleneck / extra hop** → keep it thin; no business logic in the gateway.
- **God gateway** → split into BFFs.

## Tools
Kong, NGINX, Envoy, AWS API Gateway, Spring Cloud Gateway, Apigee.

## Interview questions
<details><summary>What belongs in an API gateway?</summary>

Routing, authentication, rate limiting, aggregation, TLS termination, observability. Not business logic.

</details>
<details><summary>API gateway vs load balancer?</summary>

A load balancer distributes traffic; a gateway also applies API policies (auth, quotas, aggregation).

</details>
<details><summary>How do you avoid the gateway becoming a bottleneck?</summary>

Run many stateless instances, keep it thin, split into BFFs when it grows.

</details>

## Takeaway
The gateway is the microservices' facade: clients see one simple API; cross-cutting concerns are handled once.
