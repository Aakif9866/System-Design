---
title: Kubernetes Workloads, Networking & Storage
group: Orchestration
tone: behavioral
level: Intermediate
tagline: Probes, resource requests/limits, Services, Ingress, network policies and persistent volumes in practice.
---
## Running an app well
```yaml
resources:
  requests: { cpu: "250m", memory: "256Mi" }   # used for scheduling (guaranteed share)
  limits:   { memory: "512Mi" }                 # exceed memory → OOMKilled
readinessProbe: { httpGet: { path: /ready, port: 8080 } }   # only receive traffic when ready
livenessProbe:  { httpGet: { path: /health, port: 8080 }, periodSeconds: 10 }  # restart if stuck
terminationGracePeriodSeconds: 30                            # time to drain after SIGTERM
```
- **Requests** decide placement and autoscaling math; set them from measured usage.
- **Readiness ≠ liveness**: a failing readiness probe removes the Pod from load balancing; a failing liveness probe restarts it. A bad liveness probe causes restart storms.
- **PodDisruptionBudget**: keep N replicas up during node maintenance.

## Networking
```text
 internet → cloud LB → Ingress controller / Gateway API (host & path routing, TLS) → Service (ClusterIP) → Pods
 inside: Pods get IPs from the CNI (Calico, Cilium); Services give stable DNS: payments.prod.svc.cluster.local
```
- Service types: ClusterIP (internal), NodePort, LoadBalancer (cloud LB per service).
- **NetworkPolicy**: default-deny, then allow only needed Pod-to-Pod traffic (zero trust inside the cluster).

## Storage
PersistentVolumeClaims request storage from a StorageClass (cloud disks). Fine for stateful sets, but for production databases a **managed database** is usually simpler and safer than running it in Kubernetes.

## Config
ConfigMaps for config, Secrets for credentials (base64, not encrypted by default → enable encryption at rest or use External Secrets), mounted as env vars or files.

## Interview questions
<details><summary>Requests vs limits?</summary>

Requests are the guaranteed resources used for scheduling; limits cap usage (memory over the limit is killed, CPU over the limit is throttled).

</details>
<details><summary>Readiness vs liveness probes?</summary>

Readiness controls whether a Pod receives traffic; liveness controls whether it's restarted.

</details>
<details><summary>How do you restrict which services can talk to the database?</summary>

NetworkPolicies with a default-deny rule and an explicit allow from the application's Pods (plus database-level credentials).

</details>

## Takeaway
Set requests from data, separate readiness from liveness, drain gracefully, route via Ingress/Gateway, and default-deny network traffic.
