---
title: Object & Blob Storage (S3)
group: Data & Storage
tone: creational
level: Intermediate
tagline: Store petabytes of files cheaply and durably, upload directly from clients, and serve them through a CDN.
---
## The idea in one line
**Object storage keeps immutable blobs (images, videos, backups, logs) addressed by a key in a flat namespace, with near-infinite capacity and 11 nines of durability.**

## Block vs file vs object
| | Block (EBS) | File (NFS/EFS) | Object (S3, GCS, MinIO) |
|---|---|---|---|
| Access | raw disk for one machine | shared filesystem paths | HTTP API: PUT/GET by key |
| Good for | databases, VM disks | shared config, legacy apps | user uploads, media, backups, data lakes |
| Scale | one volume | limited | practically unlimited |

## Design patterns
- **Pre-signed URLs:** the server signs a short-lived URL; the browser uploads directly to the bucket. App servers never handle the bytes.
- **Multipart upload** for big files: parallel parts, resumable after failures.
- **Metadata in a DB, bytes in the bucket:** `files(id, owner, key, size, content_type, status)`; the bucket key is often `user/{id}/{uuid}.jpg`.
- **Events:** "object created" notifications trigger processing (thumbnails, virus scan, transcoding) through a queue.
- **Serve via CDN**, never directly from the bucket at scale.
- **Lifecycle rules:** move old objects to cheaper tiers (infrequent access, archive) or delete after N days.

## How it stays durable
Objects are split and **erasure coded** (e.g. 10 data + 4 parity chunks) across disks and availability zones; any 10 of 14 chunks can rebuild the object. Cheaper than storing 3 full copies.

## Interview questions
<details><summary>How do you let users upload a 2 GB video?</summary>

Pre-signed multipart upload direct to the bucket, the client uploads parts in parallel and retries failed parts; then an event triggers processing.

</details>
<details><summary>Why keep metadata in a database?</summary>

Object stores are poor at queries; ownership, permissions, search and listing belong in a DB, with the bucket key as a pointer.

</details>
<details><summary>Erasure coding vs replication?</summary>

Erasure coding gives similar durability with ~1.4× storage instead of 3×, at the cost of more CPU and slower repairs.

</details>

## Takeaway
Bytes in object storage, metadata in a database, uploads via pre-signed URLs, delivery via CDN, processing via events.
