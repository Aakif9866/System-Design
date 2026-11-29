---
title: Privacy, PII & Data Governance for AI
group: Quality & Safety
tone: hld
level: Intermediate
tagline: Keep personal and confidential data safe across prompts, logs, embeddings, training and providers.
---
## Where data leaks in AI systems
- Prompts and responses stored in **logs/traces**.
- **Embeddings** and vector stores (they can encode sensitive text; treat them as the data itself).
- **Caches** shared across users.
- **Third-party providers** (retention, region, training use).
- Model outputs revealing other users' data (bad retrieval permissions, shared memory).

## Controls
| Control | How |
|---|---|
| Data minimisation | send only needed fields; mask account numbers, emails |
| PII detection/redaction | detectors (e.g. Presidio, regexes, classifiers) before logging or before calling external models where policy requires |
| Access control at retrieval | filter by document ACLs per user |
| Tenant isolation | separate indexes/namespaces/keys per tenant |
| Retention | short log retention, deletion pipelines that also remove embeddings and caches |
| Provider choice | check retention terms, zero-data-retention options, regional processing/data residency, no-training commitments |
| Encryption | at rest and in transit; customer-managed keys for regulated customers |

## Regulations to know by name
GDPR (EU), DPDP Act (India), HIPAA (US health), SOC 2 and ISO 27001 (security attestations), plus the EU AI Act for AI-specific obligations. In interviews, show you'd involve legal/security and design for deletion and audit from day one.

## Interview questions
<details><summary>A user asks to delete their data. What must you delete in a RAG system?</summary>

Source records, chunks, embeddings in the vector store, caches, memories, logs/traces containing their content, and any derived datasets, per your retention policy.

</details>
<details><summary>Are embeddings anonymous?</summary>

No. Text can often be partially reconstructed or inferred from embeddings; protect them like the original data.

</details>
<details><summary>How do you prevent one tenant's data appearing in another's answers?</summary>

Separate namespaces or strict tenant filters on retrieval, per-tenant caches and memories, and tests that try cross-tenant access.

</details>

## Takeaway
Minimise, redact, isolate tenants, filter by permissions at retrieval, keep retention short, and choose providers with the right data terms.
