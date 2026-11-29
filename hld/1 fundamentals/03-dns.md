---
title: How DNS Works
group: Fundamentals
tone: concept
level: Beginner
tagline: The internet's phone book — resolving google.com to an IP through a hierarchy of cached servers.
source: Shrayansh · How DNS works
---
## The idea in one line
**DNS (Domain Name System) translates human names like `www.example.com` into IP addresses like `93.184.216.34`.**

## The resolution journey
```text
 Browser cache → OS cache → (router cache)
        │ miss
        ▼
 Recursive resolver (your ISP / 8.8.8.8 / 1.1.1.1)
        │ 1. "where is .com?"
        ▼
 Root server (13 logical, hundreds of anycast copies) ──▶ "ask the .com TLD servers"
        │ 2.
        ▼
 TLD server (.com) ──▶ "ask example.com's authoritative servers (ns1.example.com)"
        │ 3.
        ▼
 Authoritative server ──▶ "www.example.com = 93.184.216.34, TTL 300"
        │
 resolver caches it for TTL seconds, returns to browser
```

## Record types to know
| Record | Maps | Example |
|---|---|---|
| A | name → IPv4 | `api.app.com → 10.0.0.5` |
| AAAA | name → IPv6 | |
| CNAME | name → another name | `www → app.netlify.app` |
| MX | mail server for the domain | |
| NS | authoritative name servers | |
| TXT | arbitrary text (verification, SPF) | |

## DNS in system design
- **TTL** controls caching: low TTL = fast failover but more lookups; high TTL = fewer lookups but slow changes.
- **DNS load balancing:** return multiple A records (round-robin) — coarse, no health awareness.
- **GeoDNS / latency-based routing:** return the closest data centre's IP (Route 53, Cloudflare).
- **Anycast:** the same IP announced from many locations; routing picks the nearest (used by root servers and CDNs).
- DNS uses **UDP port 53** (TCP for large responses/zone transfers).

## Interview questions
<details><summary>What does TTL control in DNS?</summary>

How long resolvers cache a record: low TTL = fast failover but more lookups, high TTL = fewer lookups but slow changes.

</details>
<details><summary>How does DNS help with global traffic?</summary>

GeoDNS/latency-based routing returns the nearest data centre; anycast announces one IP from many locations.

</details>
<details><summary>A vs CNAME record?</summary>

A maps a name to an IPv4 address; CNAME maps a name to another name.

</details>

## Takeaway
DNS is a hierarchical, heavily cached lookup — and a simple first layer of global traffic routing.
