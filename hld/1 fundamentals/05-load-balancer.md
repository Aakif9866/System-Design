---
title: Load Balancer & Algorithms
group: Fundamentals
tone: concept
level: Beginner
tagline: Spread traffic across servers with static and dynamic algorithms, health checks and no single point of failure.
source: Shrayansh · Load Balancer & Algorithms + Piyush Garg · Crash Course
---
## The idea in one line
**A load balancer receives every request and forwards it to one healthy server from a pool, so no single server is overwhelmed.**

## Why
- Horizontal scaling (add servers, LB includes them).
- High availability — **health checks** remove dead servers automatically.
- Zero-downtime deploys — drain one server at a time.

## L4 vs L7
| Layer 4 (transport) | Layer 7 (application) |
|---|---|
| routes by IP + port, doesn't read the request | reads HTTP: path, headers, cookies |
| very fast | smarter: `/api` vs `/images`, A/B testing, auth |
| AWS NLB | AWS ALB, Nginx, Envoy |

## Algorithms
### Static (don't look at server load)
- **Round robin** — 1, 2, 3, 1, 2, 3… Simple; assumes equal servers and equal requests.
- **Weighted round robin** — a server with weight 3 gets 3× the traffic (bigger machines).
- **IP hash** — `hash(clientIP) % N` → same client hits the same server (sticky sessions). Breaks when N changes — fix with **consistent hashing**.

### Dynamic (look at current state)
- **Least connections** — send to the server with the fewest active connections. Great for long-lived connections (WebSocket).
- **Weighted least connections** — connections ÷ weight.
- **Least response time** — fastest recently responding server.

```viz load-balancer
```

## Avoid the LB being a single point of failure
Run LBs in pairs (**active–passive** with a floating IP, or **active–active** behind DNS). Cloud LBs do this for you.

## Sticky sessions — avoid if possible
Keeping a user on one server makes scaling and failover harder. Prefer **stateless servers** with sessions stored in Redis or in a JWT.

## Interview questions
<details><summary>L4 vs L7 load balancing?</summary>

L4 routes by IP/port without reading the request (fast); L7 reads HTTP (paths, headers, cookies) for smarter routing.

</details>
<details><summary>When is least-connections better than round robin?</summary>

When requests have very different durations or connections are long-lived (WebSockets).

</details>
<details><summary>How do you avoid the load balancer being a single point of failure?</summary>

Run redundant LBs (active-passive with a floating IP or active-active behind DNS); managed cloud LBs do this for you.

</details>

## Takeaway
Static algorithms are simple and predictable; dynamic ones adapt to real load. The C++ shows four of them side by side.
