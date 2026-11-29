---
title: "Lab: Containerise a Service & Run the Stack with Compose"
group: Hands-on Labs
tone: project
level: Beginner
difficulty: Beginner
stack: Docker · Docker Compose · Node/TS
kind: project
tagline: Write a production-grade Dockerfile, then run app + Postgres + Redis with health checks, volumes and env config.
---
## What you'll build
Containerise one of the HLD projects (e.g. the URL shortener) and run its full local stack with one command, including health checks, persistent volumes and graceful shutdown.

## What you'll learn
[Containers & Docker](/devops/03-containers-docker/) · [Twelve-factor](/devops/04-twelve-factor-apps/) · [Linux essentials](/devops/02-linux-networking-for-sd/)

## Stack & libraries
Docker, Docker Compose v2, `hadolint` (Dockerfile linter), `dive` (inspect image layers), Trivy (scan).

## Milestones
- [ ] Multi-stage Dockerfile, non-root user, exec-form CMD, `.dockerignore`
- [ ] Image under 200 MB; inspect layers with `dive`
- [ ] Handle SIGTERM: stop accepting requests, finish in-flight ones, exit
- [ ] Compose file below: app + Postgres + Redis with health checks and `depends_on: condition: service_healthy`
- [ ] Config via environment variables / `.env` (no secrets in the image)
- [ ] Named volume for Postgres data; confirm data survives `docker compose down && up`
- [ ] Lint with hadolint and scan with Trivy; fix critical findings
- [ ] Tag images with the git SHA

## Done when
`docker compose up` starts a healthy stack from scratch, the app shuts down gracefully, and the image passes lint and scan.

## Stretch goals
Distroless runtime image · BuildKit cache mounts · a `compose.override.yaml` for local development with hot reload.
