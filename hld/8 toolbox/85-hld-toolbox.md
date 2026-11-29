---
title: HLD Toolbox — Libraries & Tools to Build With
group: Toolbox
tone: creational
level: Intermediate
kind: toolbox
tagline: The web-stack libraries, infrastructure and testing tools behind every hands-on project, with alternatives.
---
## How to use this page
Pick one stack and stick with it across projects; the concepts transfer. Defaults below are TypeScript/Node because they match the capstone (Next.js). Go and Python equivalents are listed so you can switch.

## Application layer
| Need | TypeScript (default) | Go | Python |
|---|---|---|---|
| HTTP API | `fastify`, Next.js route handlers | `net/http`, `chi`, `echo` | FastAPI |
| Validation | `zod` | `go-playground/validator` | Pydantic |
| ORM / SQL | `drizzle-orm`, Prisma, `pg` | `pgx`, `sqlc` | SQLAlchemy, `asyncpg` |
| Redis | `ioredis` | `go-redis` | `redis-py` |
| Kafka/Redpanda | `kafkajs` | `franz-go`, `sarama` | `confluent-kafka` |
| Background jobs | `bullmq` | `asynq` | `arq`, Celery |
| WebSockets | `ws`, `socket.io` | `gorilla/websocket`, `nhooyr/websocket` | `websockets`, FastAPI WebSocket |
| Auth / JWT | `jose`, Auth.js | `golang-jwt` | `pyjwt`, Authlib |
| Logging | `pino` | `slog`, `zap` | `structlog` |
| Metrics/tracing | `prom-client`, `@opentelemetry/sdk-node` | `prometheus/client_golang`, OTel Go | `prometheus-client`, OTel Python |
| Testing | `vitest`, Playwright | `testing`, `testify` | `pytest` |

## Infrastructure (run locally with Docker Compose)
| Need | Tool | Notes |
|---|---|---|
| Relational DB | Postgres 16 | add `pgvector` for AI projects |
| Cache / locks / queues | Redis 7 (or Valkey) | sorted sets, Lua, streams |
| Event streaming | Redpanda | Kafka API, single container, built-in console |
| Object storage | MinIO | S3 API locally |
| Reverse proxy / LB | Nginx, HAProxy, Caddy, Envoy | |
| Search | OpenSearch / Elasticsearch, Meilisearch | Meilisearch is simplest to start |
| Analytics | ClickHouse, DuckDB | DuckDB for quick local analysis |
| Email testing | Mailpit | catches all outgoing mail |
| Observability | Prometheus, Grafana, Loki, Tempo/Jaeger, OTel Collector | `grafana/otel-lgtm` image bundles them |

## Testing and load
| Tool | Use |
|---|---|
| `k6` | scripted load tests (HTTP, WebSocket), thresholds on p95 |
| `hey` / `oha` | quick one-line HTTP benchmarks |
| Testcontainers | real Postgres/Redis/Kafka in integration tests |
| Toxiproxy | inject latency/failures between services (chaos testing) |

## A starter docker-compose skeleton
```yaml
services:
  postgres: { image: postgres:16, environment: { POSTGRES_PASSWORD: dev }, ports: ["5432:5432"] }
  redis:    { image: redis:7, ports: ["6379:6379"] }
  redpanda:
    image: redpandadata/redpanda:latest
    command: redpanda start --overprovisioned --smp 1 --memory 1G --node-id 0 --check=false
    ports: ["9092:9092"]
  minio:    { image: minio/minio, command: server /data --console-address ":9001", ports: ["9000:9000", "9001:9001"] }
```

## Takeaway
One language, Postgres + Redis + Redpanda + MinIO in Compose, OpenTelemetry for visibility, k6 for proof. That covers every project in this track.
