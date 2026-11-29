import dynamic from "next/dynamic";
import type { ComponentType } from "react";

// id used in ```viz <id>``` fences -> lab component, loaded on demand
const lab = (load: () => Promise<ComponentType>) => dynamic(load, { ssr: false, loading: () => <div className="viz viz-loading" aria-busy="true" /> });

export const LABS: Record<string, ComponentType> = {
  "hash-ring": lab(() => import("./data").then((m) => m.HashRingLab)),
  "lru": lab(() => import("./data").then((m) => m.LruLab)),
  "bloom": lab(() => import("./data").then((m) => m.BloomLab)),
  "quorum": lab(() => import("./data").then((m) => m.QuorumLab)),
  "kafka": lab(() => import("./data").then((m) => m.KafkaLab)),
  "rate-limiter": lab(() => import("./traffic").then((m) => m.RateLimiterLab)),
  "load-balancer": lab(() => import("./traffic").then((m) => m.LoadBalancerLab)),
  "circuit-breaker": lab(() => import("./traffic").then((m) => m.CircuitBreakerLab)),
  "rag": lab(() => import("./platform").then((m) => m.RagLab)),
  "llm-serving": lab(() => import("./platform").then((m) => m.LlmServingLab)),
  "deploy": lab(() => import("./platform").then((m) => m.DeployLab)),
  "autoscaler": lab(() => import("./platform").then((m) => m.AutoscalerLab)),
};
