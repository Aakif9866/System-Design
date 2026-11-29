---
title: Containers & Docker
group: Foundations
tone: concept
level: Beginner
tagline: What a container really is (namespaces + cgroups), how images and layers work, and production-grade Dockerfiles.
---
## The idea in one line
**A container is an ordinary Linux process isolated with namespaces (what it can see) and limited with cgroups (what it can use), started from an image that packages the app and its dependencies.**

> A shipping container: the same box works on any ship, truck or crane.

## Containers vs virtual machines
| VM | Container |
|---|---|
| full guest OS on a hypervisor | shares the host kernel |
| GBs, boots in minutes | MBs, starts in milliseconds |
| strong isolation | process-level isolation (lighter, weaker) |

## Images and layers
Each Dockerfile instruction creates a cached, read-only **layer**. Order instructions from least to most frequently changing so rebuilds reuse cache.

## A production Dockerfile (multi-stage)
```dockerfile
# build stage: has compilers and dev dependencies
FROM node:22-slim AS build
WORKDIR /app
COPY package*.json ./
RUN npm ci
COPY . .
RUN npm run build && npm prune --omit=dev

# runtime stage: small, no build tools
FROM node:22-slim
WORKDIR /app
ENV NODE_ENV=production
COPY --from=build /app/node_modules ./node_modules
COPY --from=build /app/dist ./dist
USER node                      # never run as root
EXPOSE 8080
HEALTHCHECK CMD node dist/health.js || exit 1
CMD ["node", "dist/server.js"]  # exec form: receives SIGTERM directly
```

## Best practices checklist
Small base images (slim/distroless), multi-stage builds, non-root user, pinned versions, `.dockerignore`, one process per container, config via environment variables, logs to stdout, image scanning in CI, immutable tags (git SHA), not `latest`.

## Interview questions
<details><summary>What are namespaces and cgroups?</summary>

Namespaces isolate what a process sees (PIDs, network, mounts, users); cgroups limit what it uses (CPU, memory, I/O).

</details>
<details><summary>Why multi-stage builds?</summary>

Build tools stay in the build stage; the final image contains only runtime files, so it's smaller, faster to pull and has less attack surface.

</details>
<details><summary>Why not deploy the `latest` tag?</summary>

It's mutable: you can't tell what's running or roll back reliably. Use immutable tags such as the git SHA or a digest.

</details>

## Takeaway
Containers are isolated processes; build small, non-root, multi-stage images with immutable tags and scan them in CI.
