---
title: Autoscaling (HPA, VPA, Cluster Autoscaler)
group: Orchestration
tone: behavioral
level: Intermediate
tagline: Scale Pods and nodes automatically on the right signals, without flapping or cold-start surprises.
---
## Three autoscalers
| Autoscaler | Scales | Signal |
|---|---|---|
| **HPA** (Horizontal Pod Autoscaler) | number of Pods | CPU, memory, or custom/external metrics (RPS, queue length) |
| **VPA** (Vertical Pod Autoscaler) | requests/limits per Pod | observed usage (recommendations or automatic) |
| **Cluster Autoscaler / Karpenter** | number of nodes | Pods pending because no node fits |
| KEDA | Pods (including scale to zero) | event sources: Kafka lag, SQS depth, cron |

## The HPA formula
```text
 desired = ceil( currentReplicas × currentMetric / targetMetric )
 e.g. 4 Pods at 90% CPU, target 60% → ceil(4 × 90/60) = 6 Pods
```
Stabilisation windows make it scale up fast and down slowly to avoid flapping.

```viz autoscaler
```

## Choosing the signal
- CPU works for CPU-bound web services.
- For queue workers: **queue depth or consumer lag** (KEDA).
- For latency-sensitive APIs: requests per Pod or p95 latency via custom metrics.
- For GPU/LLM servers: pending requests or KV-cache utilisation (see the AI track).

## Pitfalls
- Requests set wrong → CPU % is meaningless → bad scaling.
- **Node provisioning takes minutes**: keep headroom (overprovisioning placeholder Pods) or scale earlier.
- Slow app startup (JVM warm-up, model loading) → scale ahead of demand, use readiness probes.
- Scale-to-zero saves money but adds cold-start latency.
- Downstream limits: scaling app Pods can overwhelm the database (connection pools!).

## Interview questions
<details><summary>HPA vs Cluster Autoscaler?</summary>

HPA changes how many Pods run; the Cluster Autoscaler adds nodes when Pods can't be scheduled and removes underused nodes.

</details>
<details><summary>What metric would you scale a Kafka consumer on?</summary>

Consumer lag (messages behind), e.g. with KEDA, capped by the number of partitions.

</details>
<details><summary>Why can autoscaling make an outage worse?</summary>

More Pods can overload a shared dependency (database connections), and slow cold starts mean new capacity arrives after the spike.

</details>

## Takeaway
Scale Pods on a signal that reflects real load, scale nodes for pending Pods, scale up fast and down slowly, and protect downstream dependencies.
