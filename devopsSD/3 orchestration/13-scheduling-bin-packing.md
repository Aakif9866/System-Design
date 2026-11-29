---
title: Scheduling & Bin-Packing
group: Orchestration
tone: behavioral
level: Advanced
tagline: How Pods get placed on nodes: filters, scoring, affinity, taints, priorities, and packing for cost vs spreading for safety.
---
## The scheduler in two steps
1. **Filter**: which nodes *can* run the Pod? (enough CPU/memory requests left, matching node selector/affinity, tolerates the node's taints, volume zone, ports).
2. **Score**: of those, which is *best*? (balance utilisation, spread across zones, image already present, affinity preferences). Highest score wins.

## Placement controls
| Control | Example |
|---|---|
| nodeSelector / node affinity | GPU Pods only on `gpu=true` nodes |
| Taints and tolerations | reserve nodes: only Pods that tolerate `dedicated=payments` land there |
| Pod anti-affinity | don't put two replicas of the same service on one node |
| Topology spread constraints | spread replicas evenly across zones |
| PriorityClass + preemption | critical Pods evict low-priority batch Pods when the cluster is full |

## Bin-packing vs spreading
```text
 bin-packing: fill nodes tightly → fewer nodes → lower cost (good for batch, dev)
 spreading:   distribute replicas → survive node/zone failures (good for prod services)
```
Real clusters mix both: spread replicas of each service across zones, pack different services densely. Karpenter-style autoscalers also pick the cheapest instance types that fit pending Pods and consolidate underused nodes.

## Requests drive everything
The scheduler uses **requests**, not actual usage. Inflated requests waste nodes; too-small requests overcommit and cause throttling/OOM. Right-size from metrics (VPA recommendations).

## Interview questions
<details><summary>How do you keep replicas from all landing on one node or zone?</summary>

Pod anti-affinity and topology spread constraints across nodes and zones.

</details>
<details><summary>How do you dedicate expensive GPU nodes to GPU workloads?</summary>

Taint the GPU nodes and add matching tolerations plus node affinity only to GPU Pods.

</details>
<details><summary>Why does the cluster look full when average CPU is 20%?</summary>

Scheduling uses requests: if requests are much higher than real usage, nodes are "full" on paper. Right-size requests.

</details>

## Takeaway
The scheduler filters then scores on requests; use affinity, taints and spread constraints for safety and bin-packing for cost.
