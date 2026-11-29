import type { ComponentType } from "react";
import { BloomLab, HashRingLab, KafkaLab, LruLab, QuorumLab } from "./data";
import { AutoscalerLab, DeployLab, LlmServingLab, RagLab } from "./platform";
import { CircuitBreakerLab, LoadBalancerLab, RateLimiterLab } from "./traffic";

// id used in ```viz <id>``` fences -> lab component
export const LABS: Record<string, ComponentType> = {
  "hash-ring": HashRingLab,
  "lru": LruLab,
  "bloom": BloomLab,
  "quorum": QuorumLab,
  "kafka": KafkaLab,
  "rate-limiter": RateLimiterLab,
  "load-balancer": LoadBalancerLab,
  "circuit-breaker": CircuitBreakerLab,
  "rag": RagLab,
  "llm-serving": LlmServingLab,
  "deploy": DeployLab,
  "autoscaler": AutoscalerLab,
};
