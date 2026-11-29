---
title: System Design for Beginners — The Big Picture
group: Fundamentals
tone: concept
level: Beginner
tagline: Every building block of a scalable system in one map, and the roadmap for the rest of HLD.
source: Piyush Garg · System Design for Beginners + Shrayansh · LLD & HLD Roadmap
---
## The idea in one line
**HLD answers: what boxes (servers, databases, caches, queues) do we need, and how do requests flow between them so the system stays fast, available and affordable as users grow?**

## Life of a request (the map you'll keep coming back to)
```text
  User ─▶ DNS ─▶ CDN (static files)
   │
   └──▶ Load Balancer ─▶ API Gateway ─▶ App servers (stateless, many copies)
                                              │          │            │
                                           Cache      Database    Message Queue ─▶ Workers
                                          (Redis)   (SQL/NoSQL)     (Kafka)      (emails, video encoding)
                                                         │
                                                Replicas / Shards        Object storage (S3)
```

| Component | Job | Learn it in |
|---|---|---|
| DNS | name → IP address | DNS |
| CDN | serve static content near the user | Caching |
| Load balancer | spread traffic, remove dead servers | Load Balancer |
| API gateway | single entry: auth, rate limit, routing | API Gateway |
| App servers | business logic; **stateless** so they scale horizontally | Scaling |
| Cache | keep hot data in memory | Caching |
| Database | durable source of truth | SQL vs NoSQL, Sharding |
| Queue | do slow work asynchronously, absorb spikes | Queues |
| Object store | files, images, videos | Video Streaming |

## Vertical vs horizontal scaling
- **Vertical (scale up):** a bigger machine. Simple, but has a ceiling and a single point of failure.
- **Horizontal (scale out):** more machines behind a load balancer. Near-unlimited, fault tolerant, but needs stateless servers and distributed data.

## The non-functional requirements (what HLD optimises)
- **Scalability** — handle growth in users/data.
- **Availability** — % of time the system works (99.9% ≈ 8.7 h downtime/year; 99.99% ≈ 52 min).
- **Latency** — how fast one request is. **Throughput** — how many requests per second.
- **Consistency** — do all users see the same data at the same time?
- **Durability** — data is never lost once acknowledged.
- **Cost** — always a trade-off.

## How to answer an HLD interview (45 min)
1. **Requirements (5 min)** — functional (what it does) + non-functional (scale, latency, consistency).
2. **Estimation (5 min)** — users, QPS, storage, bandwidth (see *Back-of-envelope*).
3. **API design (5 min)** — key endpoints.
4. **High-level diagram (10 min)** — the boxes above, only those you need.
5. **Deep dive (15 min)** — database schema, scaling the bottleneck, caching, failure handling.
6. **Trade-offs (5 min)** — what you'd change at 10× scale.

## Roadmap of this track
Fundamentals → Data & Storage → Async & Events → Microservices & Resilience → Security → Case Studies.

## Interview questions
<details><summary>How do you start an HLD interview?</summary>

Clarify functional and non-functional requirements, then estimate scale (users, QPS, storage) before drawing anything.

</details>
<details><summary>Why must app servers be stateless to scale horizontally?</summary>

Any request can then go to any server; sessions live in a shared store or token, so servers can be added or killed freely.

</details>
<details><summary>Latency vs throughput?</summary>

Latency is how long one request takes; throughput is how many requests per second the system handles. Optimising one can hurt the other (batching).

</details>

## Takeaway
HLD is choosing the right building blocks and justifying every trade-off with numbers.
