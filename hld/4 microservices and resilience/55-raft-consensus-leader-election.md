---
title: Consensus with Raft & Leader Election
group: Microservices & Resilience
tone: behavioral
level: Advanced
tagline: How etcd, ZooKeeper-like systems and Kafka KRaft agree on one leader and one log even when machines fail.
---
## The idea in one line
**Consensus lets a group of machines agree on a single sequence of decisions (a replicated log), as long as a majority is alive and can talk.**

> A committee that only acts on decisions a majority voted for. If the chair disappears, members elect a new chair; a minority cut off in another room can't pass anything.

## Why we need it
Leader election (only one primary DB), distributed configuration (etcd for Kubernetes), locks, metadata for Kafka/Elasticsearch. Without consensus you get **split brain**: two leaders accepting conflicting writes.

## Raft in three parts
### 1. Leader election
```text
 roles: Follower → (timeout, no heartbeat) → Candidate → (majority votes) → Leader
 time is split into terms: term 1, term 2, ...   each node votes once per term
 election timeouts are randomised (150–300 ms) so candidates rarely tie
```
### 2. Log replication
```text
 client → Leader: "SET x=5"
 Leader appends to its log, sends AppendEntries to followers
 once a MAJORITY has stored it → entry is COMMITTED → applied to the state machine → reply to client
```
### 3. Safety
A candidate only wins if its log is at least as up to date as a majority's, so a new leader always has every committed entry. Stale leaders from older terms are ignored.

## Majority math
A cluster of **2f + 1** nodes tolerates **f** failures: 3 nodes survive 1, 5 survive 2. Even numbers add cost without extra tolerance. Writes need a majority round trip, so consensus clusters stay small (3–7) and are used for **metadata and coordination**, not bulk data.

## Where you meet it
etcd (Kubernetes), Consul, CockroachDB/TiDB (Raft per range), Kafka KRaft, MongoDB elections (Raft-like). ZooKeeper uses ZAB, a cousin; Paxos is the older, harder-to-explain relative.

## Interview questions
<details><summary>Why 3 or 5 nodes, not 4?</summary>

A majority of 4 is 3, so 4 nodes still only tolerate 1 failure, same as 3, at higher cost.

</details>
<details><summary>What prevents two leaders?</summary>

A leader needs a majority of votes in a term, and two majorities always overlap; nodes reject messages from older terms.

</details>
<details><summary>When is an entry committed?</summary>

When the leader has replicated it to a majority of nodes (in its current term).

</details>

## Takeaway
Raft = randomised elections + majority-replicated log + "most up-to-date log wins". Use a consensus store for coordination; don't build your own.
