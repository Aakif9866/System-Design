---
title: Cricbuzz — Live Cricket Score
group: Machine Coding
tone: project
level: Intermediate
tagline: Model matches, innings and balls, update the scorecard ball by ball, and push updates to subscribers.
---
## Requirements
- Matches between two teams; innings; overs of 6 legal balls.
- Record each **ball** (runs, wide, no-ball, wicket); derive score, overs, run rate.
- Fans subscribe to a match and get updates after every ball; commentary entries.
- Match formats (T20, ODI) have different over limits.

## Design
```text
 Match(teamA, teamB, format) ◆──▶ * Innings(battingTeam) ◆──▶ * Ball(over, ballNo, runs, extra, wicket)
   recordBall(event) → update innings → notify observers
 MatchFormat ◁── T20(20 overs), ODI(50 overs)            ← Strategy
 Observer ◁── ScoreboardView, CommentaryFeed, PushNotifier ← Observer
```
**Derive, don't duplicate:** total runs, wickets and overs are computed from the ball list (or updated incrementally from it), so they can never disagree with the ball-by-ball record.

## Interview questions
<details><summary>Why do wides and no-balls matter for the model?</summary>

They add runs but aren't legal deliveries, so they don't advance the ball count in the over.

</details>
<details><summary>How would this scale to millions of viewers?</summary>

HLD: one scorer writes events to Kafka; a fan-out layer pushes to clients via WebSockets/SSE with CDN-cached snapshots for polling clients.

</details>
<details><summary>Where does the Observer pattern fit?</summary>

The match is the subject; scoreboards, commentary and notifications subscribe and react to each ball.

</details>

## Takeaway
Ball events are the source of truth; innings and scorecards are derived; observers push updates.
