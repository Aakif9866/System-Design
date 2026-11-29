---
title: "Project: Load Balancing & Reverse Proxy with Nginx"
group: Hands-on Projects
tone: project
level: Beginner
difficulty: Beginner
stack: Nginx · Docker Compose · any small API
kind: project
tagline: Configure Nginx as a reverse proxy: algorithms, health checks, TLS, caching and zero-downtime deploys.
---
## What you'll build
Three copies of a tiny API behind Nginx. Try every algorithm, kill instances, add TLS, cache responses, and do a rolling deploy without dropping requests. Mostly configuration, which is exactly how this is done in real life.

## What you'll learn
[Load balancer algorithms](/hld/05-load-balancer/) · [Proxy vs reverse proxy](/hld/04-proxy-reverse-proxy/) · [CDN & caching](/hld/43-cdn-deep-dive/) · [High availability](/hld/30-high-availability/)

## Architecture
```text
 curl / k6 ─▶ Nginx :443 (TLS termination, proxy_cache) ─▶ upstream api { api-1; api-2; api-3; }
```

## Stack & libraries
| Concern | Tool |
|---|---|
| Proxy | `nginx` (open source) |
| Backends | any 20-line server that returns its hostname (Node `http`, Python `http.server`) |
| TLS | `mkcert` for local certificates |
| Load test | `k6` or `hey` |
| Alternatives | HAProxy · Caddy · Envoy · Traefik |

## Milestones
- [ ] Compose 3 backends that respond with their container name and a random 10–200 ms delay
- [ ] Round robin upstream; confirm distribution with 100 requests
- [ ] Switch to `least_conn`, then `ip_hash`; compare distributions and explain them
- [ ] Weighted upstream (`weight=3`) for one server
- [ ] Passive health checks (`max_fails`, `fail_timeout`); stop a container mid-test and watch failover
- [ ] TLS with mkcert, redirect HTTP → HTTPS, enable HTTP/2
- [ ] `proxy_cache` for a GET endpoint; check `X-Cache-Status` HIT/MISS
- [ ] Rolling deploy: drain one backend at a time while k6 runs; zero failed requests
- [ ] Per-IP rate limiting with `limit_req`

## Done when
You can switch algorithms, survive a backend crash with no client errors, serve HTTPS, and deploy without downtime.

## Stretch goals
Active health checks with HAProxy · path-based routing to two services · blue-green switch with one config reload.
