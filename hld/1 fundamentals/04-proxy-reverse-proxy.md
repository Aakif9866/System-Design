---
title: Proxy vs Reverse Proxy (vs VPN vs Load Balancer)
group: Fundamentals
tone: concept
level: Beginner
tagline: Who the middleman is protecting decides its name — the client (forward proxy) or the server (reverse proxy).
source: Shrayansh · Proxy vs Reverse Proxy
---
## Forward proxy — sits in front of **clients**
```text
 Client A ┐
 Client B ┼──▶ Forward Proxy ──▶ Internet (servers see the proxy's IP, not the clients')
 Client C ┘
```
**Uses:** hide client identity, bypass geo-blocks, corporate content filtering, caching for an office network, logging/monitoring outbound traffic.

## Reverse proxy — sits in front of **servers**
```text
                                   ┌──▶ Server 1
 Internet ──▶ Reverse Proxy ───────┼──▶ Server 2   (clients see only the proxy)
               (Nginx, Envoy)      └──▶ Server 3
```
**Uses:**
- **Load balancing** across servers.
- **SSL/TLS termination** — decrypt once at the edge.
- **Caching** and compression of responses.
- **Security** — hide internal servers, absorb DDoS, WAF rules.
- **Routing** — `/api` → API servers, `/static` → file servers.

## How they compare
| | Protects / represents | Typical tools |
|---|---|---|
| Forward proxy | clients | Squid, corporate proxies |
| Reverse proxy | servers | Nginx, HAProxy, Envoy, Cloudflare |
| Load balancer | servers (a *specialised* reverse proxy focused on distributing load) | AWS ALB/NLB, HAProxy |
| API gateway | microservices (reverse proxy + auth, rate limiting, aggregation) | Kong, AWS API Gateway |
| VPN | client — encrypts **all** device traffic at the network layer, puts you "inside" a private network | WireGuard, OpenVPN |

**Proxy vs VPN:** a proxy usually handles one app's traffic (e.g. browser) and may not encrypt; a VPN tunnels and encrypts everything from the device.

## Interview questions
<details><summary>Forward vs reverse proxy?</summary>

A forward proxy acts for clients (hides them, filters outbound); a reverse proxy acts for servers (load balancing, TLS termination, caching).

</details>
<details><summary>Is a load balancer a reverse proxy?</summary>

Yes, a specialised one focused on distributing traffic across healthy servers.

</details>
<details><summary>Proxy vs VPN?</summary>

A proxy usually handles one application's traffic; a VPN encrypts and tunnels all of a device's traffic at the network layer.

</details>

## Takeaway
Forward proxy = client's agent. Reverse proxy = server's receptionist. Load balancers and API gateways are reverse proxies with extra jobs.
