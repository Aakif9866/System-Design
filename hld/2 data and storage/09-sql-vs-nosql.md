---
title: SQL vs NoSQL
group: Data & Storage
tone: creational
level: Beginner
tagline: Relational tables with ACID vs flexible, horizontally scalable stores — and how to pick per use case.
source: Shrayansh · SQL vs NoSQL
---
## SQL (relational)
Data in **tables** with fixed **schema**, rows linked by **foreign keys**, queried with SQL (joins!). MySQL, PostgreSQL, Oracle.

**ACID transactions:**
- **Atomicity** — all steps succeed or none (debit + credit).
- **Consistency** — constraints always hold (balance ≥ 0, FK valid).
- **Isolation** — concurrent transactions don't see each other's half-done work.
- **Durability** — committed data survives crashes (write-ahead log).

## NoSQL — four families
| Type | Model | Examples | Great for |
|---|---|---|---|
| **Key-value** | `key → blob` | Redis, DynamoDB | cache, sessions, carts |
| **Document** | JSON documents | MongoDB, Couchbase | product catalogues, user profiles, CMS |
| **Wide-column** | rows with dynamic columns, partitioned | Cassandra, HBase, Bigtable | time series, chat messages, huge write loads |
| **Graph** | nodes + edges | Neo4j, Neptune | social graphs, recommendations, fraud rings |

NoSQL usually follows **BASE**: **B**asically **A**vailable, **S**oft state, **E**ventually consistent.

## Head to head
| | SQL | NoSQL |
|---|---|---|
| Schema | fixed, migrations | flexible / schemaless |
| Scaling | vertical first; sharding is hard | horizontal by design (partitioning built in) |
| Relationships | joins | denormalise / embed |
| Transactions | strong ACID | limited (single-item / per-partition), improving |
| Query flexibility | ad-hoc SQL | query patterns must be designed up front |

## How to choose
- Money, orders, inventory, anything with relationships + strong correctness → **SQL**.
- Massive scale, simple access by key, flexible/evolving schema, high write throughput → **NoSQL**.
- Real systems are **polyglot**: Postgres for orders, Redis for cache, Cassandra for chat history, Elasticsearch for search, S3 for files.

## Interview tip
Justify with the access pattern: "Messages are written constantly and read by `(chat_id, time)`. That's a wide-column partition key + clustering key → Cassandra."

## Interview questions
<details><summary>When would you choose NoSQL over SQL?</summary>

Massive scale with simple key-based access, flexible schema, or very high write throughput; SQL for relationships and strong transactions.

</details>
<details><summary>What does ACID mean?</summary>

Atomicity, Consistency, Isolation, Durability: the guarantees of a database transaction.

</details>
<details><summary>What is polyglot persistence?</summary>

Using different databases for different needs in one system (Postgres for orders, Redis cache, Elasticsearch search).

</details>

## Takeaway
SQL for relationships and correctness; NoSQL for scale and flexibility. Pick by access pattern, not hype.
