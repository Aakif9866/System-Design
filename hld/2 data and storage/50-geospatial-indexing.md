---
title: Geospatial Indexing (Geohash, Quadtree, H3)
group: Data & Storage
tone: creational
level: Advanced
tagline: Find "drivers within 2 km" without scanning every driver, the core of Uber, Zomato and Tinder.
---
## The problem
"Find nearby restaurants" with millions of points: computing the distance to every point per request is O(n). We need an index that turns 2-D proximity into fast lookups.

## Geohash
Repeatedly split the world in half (longitude, then latitude, alternating), writing 0/1 bits; encode in base32.
```text
 tdr1y   ≈ a 5 km cell in Bengaluru
 tdr1yw  ≈ 1.2 km cell inside it          longer prefix = smaller cell
 nearby points usually share a prefix → index the string, query by prefix
```
- Query = rider's cell **plus its 8 neighbours** (a point near a cell edge has neighbours with different prefixes), then exact distance on the few candidates.
- Works in any database with a string index or in Redis (`GEOADD`/`GEOSEARCH` use geohash internally).

## Quadtree
Recursively split a region into 4 quadrants **until each holds ≤ k points**. Dense cities get tiny cells, deserts stay big. Good in memory for uneven density; rebalancing needed as points move.

## Uber H3
Hexagonal hierarchical grid: every hexagon has 6 equidistant neighbours (squares have 8 at two distances), making ring searches and surge areas uniform.

## Moving objects (drivers)
Drivers send location every ~4 s. Store current cell in memory (Redis/ in-memory sharded by city), update only when the cell changes, and don't write every ping to the main DB.

## Interview questions
<details><summary>Why query neighbouring cells too?</summary>

Two points can be metres apart but on opposite sides of a cell boundary with different geohash prefixes.

</details>
<details><summary>Geohash vs quadtree?</summary>

Geohash is a fixed grid easy to store in any DB; a quadtree adapts to density but lives in memory and needs rebalancing.

</details>
<details><summary>How do you shard a geo service?</summary>

By region/city or by cell prefix, so nearby queries hit one shard.

</details>

## Takeaway
Turn locations into cells (geohash/H3), look up the cell and its neighbours, then compute exact distances on a handful of candidates.
