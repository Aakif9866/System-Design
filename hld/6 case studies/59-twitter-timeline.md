---
title: Design Twitter / X Timeline (Fan-out)
group: Case Studies
tone: project
level: Advanced
tagline: Fan-out on write vs on read, the celebrity problem, and how timelines are built and cached.
kind: case-study
---
## Requirements
Post tweets (280 chars), follow users, **home timeline** (tweets from people you follow, newest/ranked), user timeline, search and trends (out of scope here). Timeline reads ≫ writes: ~300k reads/s vs ~6k tweets/s.

## The core decision: when to assemble timelines
### Fan-out on write (push)
```text
 Alice tweets → look up her 2,000 followers → insert tweet id into each follower's timeline cache
 reading a timeline = one Redis list read  ✓ fast reads
```
✗ A celebrity with 100 M followers → 100 M writes per tweet; slow, wasteful for inactive followers.

### Fan-out on read (pull)
```text
 Bob opens the app → fetch latest tweets from each of the 300 people he follows → merge → sort
```
✓ cheap writes ✗ slow reads (hundreds of queries per timeline).

### Hybrid (what Twitter does)
- Push for normal accounts; **don't fan out for accounts with > N followers** (celebrities).
- At read time: timeline cache (pushed tweets) **+ pull recent tweets from the few celebrities you follow** → merge → rank.
- Skip fan-out to users inactive for 30+ days; rebuild their timeline on next login.

## Architecture
```text
 POST /tweet ─▶ Tweet service ─▶ Tweets store (sharded by tweet_id, Snowflake ids)
                     └─ Kafka: TweetCreated ─▶ fan-out workers ─▶ Redis timeline lists (cap ~800 ids per user)
 GET /timeline ─▶ Timeline service ─▶ Redis list + celebrity pull ─▶ hydrate tweets (cache) ─▶ rank ─▶ client
 Social graph service: followers/following (sharded by user_id)
```

## Details that matter
- Store **ids only** in timelines; hydrate tweet bodies from a tweet cache (one copy of each tweet).
- Cap timeline length; older history pages fall back to pull.
- Deletes: remove from the tweet store; timelines filter missing ids on hydration.

## Interview questions
<details><summary>Fan-out on write vs read?</summary>

Write: precompute each follower's timeline (fast reads, expensive for big accounts). Read: assemble at request time (cheap writes, slow reads). Hybrid uses both.

</details>
<details><summary>Why store tweet ids rather than full tweets in timelines?</summary>

Memory: a tweet appears in thousands of timelines; ids are small and the body is cached once.

</details>
<details><summary>How do you avoid wasting fan-out on inactive users?</summary>

Skip them and rebuild their timeline lazily when they return.

</details>

## Takeaway
Push for the many, pull for the few celebrities, store ids in capped Redis lists, hydrate from a tweet cache.
