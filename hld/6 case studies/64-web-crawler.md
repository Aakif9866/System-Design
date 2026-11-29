---
title: Design a Web Crawler
group: Case Studies
tone: project
level: Advanced
tagline: Crawl billions of pages politely: URL frontier, per-host politeness, dedupe with Bloom filters, and robots.txt.
kind: case-study
---
## Requirements
Start from seed URLs, fetch pages, extract links, keep crawling; store pages for indexing. ~1 billion pages/month (~400 pages/s), respect robots.txt and don't hammer any single site, avoid duplicates and traps.

## Architecture
```text
 seeds ─▶ URL Frontier ─▶ fetcher workers ─▶ DNS cache ─▶ HTTP fetch ─▶ content store (S3)
             ▲                                                    │
             │                                     parser: extract links, text, metadata
             │                                                    │
             └── URL filter ◀── "seen URL?" (Bloom filter + DB) ◀─┘
                     ↳ normalise, robots.txt check, depth/domain limits
            content dedupe: hash(page) / SimHash for near-duplicates ─▶ skip copies
```

## The URL frontier (the interesting part)
- **Prioritisation** front queues: important/fresh pages (PageRank, change rate) first.
- **Politeness** back queues: **one queue per host**, each with a "next allowed fetch time", so at most one connection per site with a delay (honouring `Crawl-delay`).
- Persisted (Kafka/disk) so a crash doesn't lose millions of URLs.

## Avoiding waste
- **URL normalisation** (lowercase host, strip fragments, sort query params) before checking "seen".
- **Bloom filter** for seen URLs: billions of entries in a few GB; false positives just skip a page occasionally.
- **Content hashes** catch identical pages at different URLs; SimHash catches near-duplicates.
- **Spider traps** (infinite calendars, session ids): cap depth and URLs per host, detect repeating patterns.

## Scaling
Partition the frontier by host hash, so each worker owns certain hosts (politeness stays local). Cache DNS aggressively (it's a hidden bottleneck). Re-crawl frequency adapts to how often each page changes.

## Interview questions
<details><summary>How do you avoid overloading a website?</summary>

Per-host queues with a minimum delay between requests, one connection per host, and respecting robots.txt and Crawl-delay.

</details>
<details><summary>Why a Bloom filter for visited URLs?</summary>

Billions of URLs fit in a few GB; a false positive only means skipping a page, which is acceptable.

</details>
<details><summary>How do you detect duplicate content?</summary>

Hash page content for exact duplicates and SimHash/MinHash for near-duplicates.

</details>

## Takeaway
Prioritised, per-host-polite frontier; normalise and Bloom-filter URLs; hash content; partition by host.
