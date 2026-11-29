---
title: API Design — REST, gRPC & GraphQL
group: Fundamentals
tone: concept
level: Intermediate
tagline: Resource modelling, status codes, pagination, versioning, and when to pick REST, gRPC or GraphQL.
---
## REST in practice
- **Resources are nouns**, HTTP methods are verbs: `GET /users/42/orders`, `POST /orders`, `PATCH /orders/7`, `DELETE /orders/7`.
- **Status codes** carry meaning: 200 OK, 201 Created (+ `Location`), 204 No Content, 400 bad input, 401 not authenticated, 403 not allowed, 404 missing, 409 conflict, 422 validation failed, 429 rate limited, 5xx server errors.
- **Idempotency:** GET/PUT/DELETE are idempotent; make POST safe with an `Idempotency-Key` header.
- Consistent error body: `{ "error": { "code": "CARD_DECLINED", "message": "...", "request_id": "..." } }`.

## Pagination
| Style | How | Trade-off |
|---|---|---|
| Offset | `?limit=20&offset=40` | simple; slow on deep pages, duplicates/skips when data changes |
| **Cursor** (keyset) | `?limit=20&after=eyJpZCI6MTIzfQ` → `WHERE id > 123 ORDER BY id LIMIT 20` | stable and fast at any depth; no "jump to page 50" |
Use cursors for feeds and large tables.

## Versioning and evolution
Prefer **additive changes** (new optional fields) so you rarely need a new version. When breaking: `/v2/...` in the path or a header. Never remove or rename a field clients use without a deprecation period.

## REST vs gRPC vs GraphQL
| | REST/JSON | gRPC | GraphQL |
|---|---|---|---|
| Transport | HTTP/1.1 or 2, JSON | HTTP/2, Protobuf (binary) | HTTP, JSON |
| Contract | OpenAPI (optional) | `.proto` (strict, codegen) | schema (strict) |
| Strengths | universal, cacheable, easy to debug | fast, streaming, typed, great service-to-service | clients fetch exactly what they need in one round trip |
| Weak spots | over/under-fetching | browsers need a proxy, harder to inspect | caching is harder, N+1 resolvers, query cost limits needed |
| Typical use | public APIs | internal microservices | mobile/web frontends aggregating many sources |

## Other essentials
Authentication (OAuth/JWT), rate limits with headers, request IDs for tracing, timeouts, filtering/sorting conventions (`?status=paid&sort=-created_at`), and webhooks for async notifications.

## Interview questions
<details><summary>Why is cursor pagination better for feeds?</summary>

New items inserted at the top don't shift pages, and the database seeks by index instead of scanning and discarding `offset` rows.

</details>
<details><summary>401 vs 403?</summary>

401: we don't know who you are (missing/invalid credentials). 403: we know who you are, and you're not allowed.

</details>
<details><summary>When would you choose gRPC?</summary>

Internal service-to-service calls needing low latency, strong contracts and streaming.

</details>

## Takeaway
Nouns + methods + correct status codes, cursor pagination, additive evolution, and the right protocol per audience.
