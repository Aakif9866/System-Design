---
title: Design Instagram (Photo Sharing + Feed)
group: Case Studies
tone: project
level: Advanced
tagline: Upload photos, follow people, scroll a personalised feed: media pipeline, social graph and feed generation.
kind: case-study
---
## Requirements
**Functional:** upload photos/videos with captions, follow/unfollow, home feed of people you follow, likes and comments, profile grid.
**Non-functional:** read-heavy (≈100:1), feed loads < 500 ms, media durable forever, eventual consistency is fine for likes/feeds.

## Estimation
500 M DAU, 100 M uploads/day → ~1,200 uploads/s; feed reads ~500M × 10/day → ~60k/s. Media 100 M × 2 MB = 200 TB/day → object storage + CDN, multiple resolutions.

## API
```text
 POST /media/upload-url            → pre-signed URL
 POST /posts {media_id, caption}   → post
 GET  /feed?cursor=...             → posts
 POST /posts/{id}/like            POST /users/{id}/follow
```

## High-level design
```text
 Client ─▶ CDN (images) ─────────────────────────────────────┐
   │                                                          │
   └▶ LB ─▶ API gateway ─┬─▶ Post service ─▶ Posts DB (Cassandra: by user_id, time)
                         ├─▶ Media service ─▶ S3 raw → queue → resize workers → S3 sizes → CDN
                         ├─▶ Graph service ─▶ follows (sharded by user_id; followers + following tables)
                         ├─▶ Feed service ─▶ Feed cache (Redis list per user: post ids)
                         └─▶ Like/comment service ─▶ counters (sharded counters / Redis) + DB
                Kafka: PostCreated ─▶ fan-out workers ─▶ push post id into followers' feed caches
```

## Deep dives
- **Feed generation**: hybrid fan-out (see *Twitter timeline*): push to followers' cached feeds for normal users, pull at read time for celebrities, merge, then **rank** (recency + engagement + relationship signals).
- **Media pipeline**: client uploads directly via pre-signed URL; an event triggers resizing (thumbnail, 640, 1080), EXIF stripping, moderation; posts go live when processing finishes.
- **Like counts**: hot posts get millions of likes/minute → sharded counters or Redis INCR with periodic flush to DB; exact counts can lag.
- **Storage**: post metadata in a wide-column store keyed by `(user_id, created_at)` for profile grids; IDs via Snowflake so they sort by time.

## Interview questions
<details><summary>How do you keep feed reads under 500 ms?</summary>

Precompute feeds into Redis (fan-out on write) for most users, hydrate post ids with a cached post store, and serve media from the CDN.

</details>
<details><summary>How do you handle a celebrity with 300 M followers posting?</summary>

Don't fan out their posts; followers pull celebrity posts at read time and merge them into their precomputed feed.

</details>
<details><summary>Why process uploads asynchronously?</summary>

Resizing and moderation take seconds; the upload should return immediately and the post publishes when processing completes.

</details>

## Takeaway
Media through object storage + CDN, social graph sharded by user, hybrid fan-out feeds in Redis, and async counters for likes.
