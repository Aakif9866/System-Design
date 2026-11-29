---
title: CDN Deep Dive
group: Fundamentals
tone: concept
level: Intermediate
tagline: Edge caches near users: push vs pull, cache keys, invalidation, and what CDNs do beyond static files.
---
## The idea in one line
**A CDN (Content Delivery Network) is a worldwide fleet of edge servers that cache your content close to users, so most requests never reach your origin.**

> Instead of one bakery in Mumbai shipping bread to the whole country, you open small outlets in every city stocked each morning.

## How a request flows
```text
 User (Delhi) ─▶ DNS/anycast ─▶ nearest edge (Delhi PoP)
                                  ├─ HIT  → respond in ~10 ms
                                  └─ MISS → origin shield (regional cache) → origin → cache at edge → respond
```
The **origin shield** is a middle tier so 300 edges missing at once don't all hit your origin.

## Pull vs push
| Pull (most common) | Push |
|---|---|
| edge fetches from origin on first request, caches per `Cache-Control` | you upload content to the CDN ahead of time |
| zero setup, first request slow | good for big, predictable releases (game patches, video) |

## Controlling caching
- `Cache-Control: public, max-age=31536000, immutable` for **fingerprinted** assets (`app.3f9a.js`): cache forever, new deploys get new names.
- `Cache-Control: s-maxage=60, stale-while-revalidate=300` for HTML/API responses that may be slightly stale.
- **Cache key** = URL (+ selected headers/cookies). Including too much (all cookies) destroys the hit rate.
- **Invalidation/purge** by URL or tag when content changes; prefer versioned URLs so you rarely need it.

## Beyond static files
TLS termination at the edge, HTTP/3, image resizing, **DDoS absorption and WAF**, edge compute (small functions for auth, A/B routing, geo redirects), video segment delivery (HLS/DASH).

## Metrics that matter
**Cache hit ratio** (aim for 90%+ on static), origin offload, edge latency (p95), bandwidth cost.

## Interview questions
<details><summary>How do you deploy new JS/CSS without serving stale files?</summary>

Fingerprint filenames with a content hash and cache them forever; the HTML references the new names. Only the (short-cached) HTML changes.

</details>
<details><summary>Can a CDN cache API responses?</summary>

Yes, for public or per-segment responses with explicit `s-maxage` and a careful cache key; never cache personalised responses on a shared key.

</details>
<details><summary>What is an origin shield?</summary>

A regional cache tier between edges and origin that collapses many edge misses into one origin request.

</details>

## Takeaway
Long-cache fingerprinted assets, short-cache dynamic content with stale-while-revalidate, keep cache keys small, and let the edge absorb traffic and attacks.
