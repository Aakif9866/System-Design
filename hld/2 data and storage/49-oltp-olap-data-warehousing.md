---
title: OLTP vs OLAP, Batch Processing & the Lakehouse
group: Data & Storage
tone: creational
level: Intermediate
tagline: Why analytics runs on a separate system, how data gets there (ETL/ELT), and columnar storage in one picture.
---
## Two kinds of workloads
| OLTP (transactions) | OLAP (analytics) |
|---|---|
| many small reads/writes by key | few huge scans and aggregations |
| "place order 1001" | "revenue by city by month for 3 years" |
| row-oriented (Postgres, MySQL) | column-oriented (BigQuery, Snowflake, Redshift, ClickHouse) |
| latency in ms, current data | seconds–minutes, historical data |

Running heavy analytics on the production database slows down customers. So data is **copied** into an analytics store.

## Columnar storage, briefly
Rows are stored column by column. A query on `amount` and `city` reads only those two columns, which compress extremely well (similar values together). That's why scanning billions of rows is fast.

## Getting data there
```text
 OLTP DBs ─┐   CDC / batch export        ┌─▶ data warehouse (SQL analytics, BI dashboards)
 events ───┼─▶ ingestion (Kafka, Fivetran) ─┤
 logs  ────┘                              └─▶ data lake (S3: Parquet files) ─▶ Spark / ML training
```
- **ETL**: transform before loading. **ELT**: load raw data, transform inside the warehouse with SQL (dbt) — the modern default.
- **Batch** (nightly Spark/SQL jobs) vs **streaming** (continuous, see Stream Processing).

## Data lake, warehouse, lakehouse
- **Lake**: cheap object storage of raw files (Parquet/JSON); flexible but messy ("data swamp").
- **Warehouse**: structured, governed, fast SQL; more expensive.
- **Lakehouse**: table formats (Delta Lake, Apache Iceberg, Hudi) add ACID transactions, schema and time travel on top of lake files: warehouse features at lake cost.

## Modelling for analytics
**Star schema**: a central fact table (orders: amount, quantity, foreign keys) surrounded by dimension tables (customer, product, date, city). Denormalised for fast joins and simple queries.

## Interview questions
<details><summary>Why are columnar databases fast for analytics?</summary>

They read only the needed columns, compress them heavily, and process them in vectorised batches.

</details>
<details><summary>ETL vs ELT?</summary>

ETL transforms in a separate engine before loading; ELT loads raw data first and transforms in the warehouse, which keeps raw history and uses the warehouse's compute.

</details>
<details><summary>What does Iceberg/Delta add to a data lake?</summary>

ACID commits, schema evolution, time travel and efficient upserts on files in object storage.

</details>

## Takeaway
Keep OLTP for serving users, move data (CDC/ELT) to columnar OLAP for analysis, and use a lakehouse for cheap, governed storage.
