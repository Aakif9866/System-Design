---
title: Kubernetes Architecture
group: Orchestration
tone: behavioral
level: Intermediate
tagline: Control plane, nodes, etcd and the reconciliation loop that makes Kubernetes self-healing.
---
## The idea in one line
**You declare desired state ("run 5 replicas of this image"); Kubernetes controllers continuously compare it with actual state and act to close the gap.**

## Components
```text
 CONTROL PLANE
   kube-apiserver  ── the only entry point (kubectl, CI, controllers); validates, authenticates, stores
   etcd            ── consistent key-value store of all cluster state (Raft!)
   scheduler       ── picks a node for each new Pod (resources, affinity, taints)
   controller-manager ── loops: Deployments → ReplicaSets → Pods, node health, endpoints...
 WORKER NODES
   kubelet         ── starts/stops containers for Pods assigned to its node, reports status
   container runtime (containerd) ── runs containers
   kube-proxy / CNI ── Service networking, Pod IPs
```

## The reconciliation loop
```text
 desired: replicas=5   observed: 4 running (a node died)
 → ReplicaSet controller creates 1 Pod → scheduler places it → kubelet starts it → observed: 5
```
Every Kubernetes feature (Deployments, autoscalers, operators) is a controller running this loop. **Operators** extend it to your own resources (e.g. a Postgres operator that handles failover and backups).

## Key objects (one line each)
Pod (one or more containers sharing network/storage) · Deployment (stateless apps, rolling updates) · StatefulSet (stable identity/storage: databases) · DaemonSet (one per node: log agents) · Job/CronJob (batch) · Service (stable virtual IP/DNS for Pods) · Ingress/Gateway (HTTP routing from outside) · ConfigMap/Secret (config) · PersistentVolume (storage) · Namespace (isolation, quotas).

## Interview questions
<details><summary>What happens when a node dies?</summary>

The node controller marks it NotReady; after a timeout its Pods are evicted, ReplicaSets create replacements, and the scheduler places them on healthy nodes.

</details>
<details><summary>Why is etcd critical?</summary>

It holds all cluster state; losing it (without backups) loses the cluster's knowledge of everything. Run it replicated (3/5 nodes) and back it up.

</details>
<details><summary>Deployment vs StatefulSet?</summary>

Deployments run interchangeable replicas; StatefulSets give each replica a stable name, ordered rollout and its own persistent volume, for stateful systems.

</details>

## Takeaway
Kubernetes is a set of controllers reconciling declared state stored in etcd; learn the core objects and the self-healing loop.
