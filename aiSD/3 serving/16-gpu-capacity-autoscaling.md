---
title: GPU Capacity Planning & Autoscaling
group: Serving
tone: structural
level: Advanced
tagline: Sizing self-hosted model fleets: memory math, utilisation, slow cold starts and scaling on the right signal.
---
## Sizing a fleet
1. **Fit the model**: weights (params × bytes) + KV cache for target concurrency + overhead must fit GPU memory (split across GPUs with tensor parallelism if needed).
2. **Measure one replica**: run a load test at your real prompt/output lengths; record max tokens/s while meeting TTFT/TPOT SLOs.
3. **Replicas** = peak tokens/s ÷ safe tokens/s per replica, plus headroom (N+1 or N+2 for failures).

## Why GPU autoscaling is hard
- **Cold starts are slow**: provisioning a GPU node + pulling a 20–100 GB model can take minutes. Scale **ahead** of demand; keep warm spare capacity; cache weights on local NVMe or pre-baked images.
- **GPUs are scarce and expensive**: idle GPUs burn money; reserved capacity is cheaper but rigid.
- **CPU utilisation is the wrong metric**. Scale on **queue depth / pending requests**, **KV-cache utilisation**, **tokens/s vs capacity**, or TTFT approaching the SLO.

## Patterns
| Pattern | Use |
|---|---|
| Baseline reserved + burst on-demand/spot | steady base load, spiky peaks |
| Separate pools per model/size | avoid noisy neighbours |
| Overflow to a hosted API | absorb spikes without owning peak GPUs |
| Batch/offline jobs on spot GPUs at night | fill idle capacity |
| Scale-to-zero for rarely used models | accept cold-start latency |

## Interview questions
<details><summary>What metric should drive autoscaling an LLM server?</summary>

Queue depth or pending tokens, KV-cache utilisation, or latency against the SLO, not CPU.

</details>
<details><summary>How do you handle multi-minute cold starts?</summary>

Predictive/scheduled scaling, warm standby replicas, local weight caches, and overflow to a hosted API during spikes.

</details>
<details><summary>How do you estimate replicas needed?</summary>

Load-test one replica at realistic lengths to find safe tokens/s under SLO, divide peak demand by it, and add failure headroom.

</details>

## Takeaway
Size by memory, measure per-replica throughput under SLO, scale on queue/latency signals, and plan around slow GPU cold starts.
