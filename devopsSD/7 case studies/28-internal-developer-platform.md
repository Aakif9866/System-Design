---
title: Design an Internal Developer Platform (Preview Environments)
group: Case Studies
tone: project
level: Advanced
tagline: Ephemeral full-stack environments per pull request: provisioning, data seeding, cost control and cleanup.
kind: case-study
---
## Requirements
Every PR gets its own working environment (frontend + services + database) at a unique URL within ~5 minutes, torn down on merge/close; hundreds active at once; cost under control; realistic but safe data.

## Architecture
```text
 PR opened → CI builds images → platform API: create env "pr-1234"
   → Kubernetes namespace + Helm release (only changed services built; others point to shared staging versions)
   → database: branch/clone from a sanitised snapshot (e.g. Neon branching, or a template DB restored per env)
   → DNS + TLS: pr-1234.preview.company.dev via wildcard certificate and ingress
   → seed data + run migrations → post URL to the PR
 PR updated → redeploy changed services   PR closed / idle 48h → destroy namespace, database branch, DNS
```

## Deep dives
- **Speed**: reuse shared services for unchanged components, pre-pulled images, warm node pools.
- **Data**: never real customer data; anonymised snapshots or synthetic seeds; copy-on-write database branches make clones instant and cheap.
- **Cost**: TTLs and idle shutdown (scale to zero after inactivity), spot nodes, quotas per team, dashboard of active environments.
- **Isolation**: namespace per environment, network policies, preview-only credentials for third-party sandboxes.
- **Developer experience**: one link in the PR, logs and status in the portal, a reset button.

## Interview questions
<details><summary>How do you make preview environments cheap?</summary>

Share unchanged services, scale idle environments to zero, enforce TTLs, use spot nodes, and use copy-on-write database branches.

</details>
<details><summary>Where does preview data come from?</summary>

Anonymised production snapshots or synthetic seed data, cloned per environment via branching or template restores; never raw customer data.

</details>
<details><summary>How do you guarantee cleanup?</summary>

Lifecycle hooks on PR close plus a reaper job that deletes environments past their TTL or idle limit.

</details>

## Takeaway
Namespace + Helm release + database branch + wildcard DNS per PR, with shared components, TTLs and idle shutdown keeping it fast and cheap.
