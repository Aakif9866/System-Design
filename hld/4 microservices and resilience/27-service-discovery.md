---
title: Service Discovery
group: Microservices & Resilience
tone: behavioral
level: Intermediate
tagline: How services find each other when instances come and go with dynamic IPs.
source: Shrayansh · Service Discovery (Eureka)
---
## The problem
With auto-scaling and containers, instances of `payment-service` start and die constantly with new IPs. Hard-coding addresses breaks immediately.

## Service registry
A database of **service name → healthy instance addresses**.
1. **Register** — an instance announces itself on startup (`payment-service @ 10.0.3.7:8080`).
2. **Heartbeat** — it renews its lease every few seconds.
3. **Expire** — no heartbeat within the TTL → removed.
4. **Lookup** — callers ask the registry for instances.

Tools: **Eureka** (Netflix/Spring), **Consul**, **etcd**, **ZooKeeper**, Kubernetes' built-in DNS + endpoints.

## Client-side vs server-side discovery
| Client-side | Server-side |
|---|---|
| client queries registry, picks an instance (client-side LB, e.g. Spring Cloud LoadBalancer) | client calls a load balancer / router, which queries the registry |
| fewer hops, smart routing | clients stay simple, language-agnostic |
| discovery logic in every client library | extra hop, LB must be highly available |
| Eureka + Ribbon | AWS ALB, Kubernetes Service, Consul + Envoy |

## Self-registration vs third-party registration
Instance registers itself (Eureka client) vs a platform registers it (Kubernetes, ECS, Registrator) — the latter keeps services unaware of discovery.

## The registry must be highly available
Run it as a replicated cluster. Eureka chooses **AP** (keeps serving possibly stale lists during partitions, with "self-preservation"); ZooKeeper/etcd are **CP**. Clients cache the instance list so a brief registry outage doesn't stop traffic.

## Interview questions
<details><summary>Client-side vs server-side discovery?</summary>

Client-side: the client queries the registry and picks an instance. Server-side: a router/LB does the lookup for the client.

</details>
<details><summary>How does a registry detect dead instances?</summary>

Instances renew a lease with heartbeats; expired leases are removed.

</details>
<details><summary>What happens if the registry goes down?</summary>

Clients use their cached instance lists; the registry itself runs as a replicated cluster.

</details>

## Takeaway
Register + heartbeat + TTL + lookup. The C++ builds a tiny registry with lease expiry and round-robin lookup.
