---
title: Gossip Protocol
group: Async & Events
tone: structural
level: Advanced
tagline: Nodes spread information like rumours — each tells a few random peers — reaching the whole cluster in O(log n) rounds.
source: Piyush Garg · Gossip Protocol
---
## The idea in one line
**Every node periodically picks a few random peers and exchanges what it knows; information spreads epidemically through the cluster without any central coordinator.**

> Office gossip: you tell 2 colleagues, each tells 2 more… in a few rounds the whole floor knows.

## Why not just broadcast?
- A central coordinator is a bottleneck and single point of failure.
- Everyone-to-everyone is O(n²) messages.
- Gossip is O(n log n) total messages, tolerates node failures and network loss, and needs no leader.

## How it works
```text
 every T ms, each node:
   pick k random peers (fanout, e.g. 3)
   send my state digest (node → heartbeat counter / version)
   merge: for each entry keep the higher version
 rounds needed ≈ log_fanout(n)   →  1000 nodes, fanout 3: ~7–10 rounds
```
### Styles
- **Push** — I send my updates. **Pull** — I ask for theirs. **Push-pull** — both (fastest convergence).
- **Anti-entropy** — compare full state (often via Merkle trees) to repair differences.
- **Rumour mongering** — spread only new updates until they get "old".

## Failure detection with gossip
Each node increments its own **heartbeat counter**; gossip spreads it. If a node's counter hasn't increased for T seconds, others mark it **suspect**, then **dead**. **SWIM** and **phi-accrual** detectors make this robust to slow networks.

## Where it's used
- **Cassandra** & **DynamoDB-style** stores: cluster membership, schema, token ring.
- **Consul / Serf** (SWIM-based membership), **Redis Cluster** node state.
- Blockchain networks (transaction propagation), Bitcoin.

## Trade-offs
Eventually consistent (not instant), some redundant messages, probabilistic guarantees. Perfect for membership and metadata; not for data needing strong consistency.

## Interview questions
<details><summary>Why is gossip scalable?</summary>

Each node talks to a few random peers per round; information reaches all n nodes in O(log n) rounds without a coordinator.

</details>
<details><summary>How is gossip used for failure detection?</summary>

Nodes gossip heartbeat counters; a node whose counter stops increasing is suspected, then declared dead.

</details>
<details><summary>What consistency does gossip give?</summary>

Eventual: updates converge, but not instantly.

</details>

## Takeaway
Gossip trades instant consistency for scalability and fault tolerance — information reaches everyone in O(log n) rounds with no leader.
