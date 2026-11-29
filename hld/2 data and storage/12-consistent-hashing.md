---
title: Consistent Hashing
group: Data & Storage
tone: creational
level: Intermediate
tagline: Place servers and keys on a ring so adding or removing a server moves only a small slice of keys.
source: Piyush Garg · Consistent Hashing + Shrayansh · Consistent Hashing
---
## The problem with `hash(key) % N`
4 cache servers, `server = hash(key) % 4`. Add a 5th: now `% 5` — **~80% of keys map to a different server**. Cache becomes nearly empty instantly, the DB gets hammered (**cache stampede**). Same disaster when a server dies.

## The ring
```text
                  0 / 2³²
              S1 ●
          k4 ·        · k1
       S3 ●              ● S2      Walk clockwise from a key's hash;
          k3 ·        · k2         the first server you meet owns it.
                ● S4
```
1. Hash **servers** onto a circle (0 … 2³²−1).
2. Hash each **key** onto the same circle.
3. A key belongs to the **next server clockwise**.

**Add S5** between S1 and S2 → only keys between S1 and S5 move to S5. **Remove S2** → only S2's keys move to the next server. On average just **K/N keys** move.

```viz hash-ring
```

## Virtual nodes
With few servers, the ring is lumpy → one server gets a huge arc. Fix: each physical server appears at **many points** (e.g. 100–200 virtual nodes: `"S1#1"`, `"S1#2"`…). Load evens out, and when a server leaves its load spreads across *many* servers rather than one neighbour. Stronger machines get more vnodes (weighting).

## Implementation in one line
A sorted map `hash → server`; lookup = `map.lower_bound(hash(key))`, wrap to `begin()` at the end. O(log V).

## Where it's used
DynamoDB, Cassandra, Riak (data partitioning), Memcached clients, CDNs, load balancers with sticky routing, Discord's chat servers.

## Interview questions
<details><summary>Why not hash(key) % N?</summary>

Changing N remaps almost every key, emptying caches and forcing massive data movement.

</details>
<details><summary>What problem do virtual nodes solve?</summary>

Uneven load with few servers, and spreading a departed server's keys across many servers instead of one.

</details>
<details><summary>Which systems use consistent hashing?</summary>

DynamoDB, Cassandra, Memcached clients, CDNs and some load balancers.

</details>

## Takeaway
Consistent hashing turns "resharding moves everything" into "resharding moves 1/N". The C++ measures exactly that.
