---
title: Build Tinder — Dating App
group: Projects
tone: project
level: Advanced
tagline: Profiles, preferences, location-based matching, swipes, mutual matches and chat.
source: Coder Army · Lecture 27
---
## Requirements
- Users create profiles with interests, age, gender, location and preferences (age range, gender, distance).
- Show **recommended** profiles: filter by preferences + distance, rank by a matching score.
- Swipe left/right; a **mutual right swipe** creates a match.
- Matched users can **chat**; both get notified on a match.

## Design
```text
 DatingApp «singleton, facade»
   ├── users: map<id, User>
   ├── LocationService «singleton» ── distance(), nearbyUsers()   (LocationStrategy: Haversine / basic)
   ├── <<interface>> Matcher ◁── BasicMatcher, InterestsMatcher, LocationMatcher   ← Strategy
   ├── swipes: map<(from,to), bool>
   ├── ChatRoom per match (messages)
   └── NotificationService «singleton» → Observer per user

 User ◆──▶ UserProfile (name, age, gender, interests, location)
      ◆──▶ Preference (genders, minAge, maxAge, maxDistance)
```

## Patterns and why
| Pattern | Use |
|---|---|
| **Strategy** | matching algorithm (interests, location, ML score) is pluggable |
| **Observer** | users are notified on match/message |
| **Singleton** | app, location service, notification service |
| **Factory** | `MatcherFactory.create(type)` |

## The recommendation pipeline
1. Candidates = users within `maxDistance` (geo index in HLD).
2. **Filter** — both users' preferences must accept each other (mutual filter!), not already swiped.
3. **Score** — e.g. `0.6 × shared-interest ratio + 0.4 × (1 − distance/max)`.
4. Sort by score, return top N.

## Match logic
`swipeRight(a, b)`: record it; if `b` already swiped right on `a` → create match + chat room + notify both.

## Interview questions
<details><summary>Filter vs score in recommendations?</summary>

Filters apply hard rules (age, gender, distance, mutual preference). Scoring ranks the survivors (interests, distance).

</details>
<details><summary>How is a match created?</summary>

Record swipes; when B already liked A and A likes B, create a match and notify both.

</details>
<details><summary>How would you scale nearby search?</summary>

Geo-indexing (geohash/H3) in HLD instead of scanning all users.

</details>

## Takeaway
Keep the *filter* (hard rules) separate from the *scorer* (soft ranking) — and make the scorer a strategy.
