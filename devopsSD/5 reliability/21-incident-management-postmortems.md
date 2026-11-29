---
title: Incident Management & Blameless Postmortems
group: Reliability
tone: creational
level: Intermediate
tagline: Roles, severity levels, communication and learning from failures without blame.
---
## During an incident
| Role | Job |
|---|---|
| **Incident commander** | coordinates, decides, keeps the timeline; doesn't debug |
| Operations / subject experts | investigate and fix |
| Communications lead | status page, stakeholders, customer updates |
| Scribe | records actions and timestamps |

**Severity levels** (SEV1: major user impact → all hands; SEV3: minor, business hours) decide who is paged and how often you communicate.

## The priority order
1. **Mitigate first**: roll back, fail over, disable the feature flag, scale up, block abusive traffic. Restore service before finding the root cause.
2. Communicate regularly (every 30 min for SEV1), even "no update yet".
3. Investigate and fix properly after users are safe.

## Blameless postmortems
Written for every significant incident, focusing on **systems and processes, not people**:
```text
 summary · impact (users, duration, SLO budget used) · timeline · contributing factors (often several)
 what went well · what went poorly · where we got lucky · action items (owner + due date, prioritised)
```
Ask "what made this mistake easy to make?" not "who did it?". People hide information when blamed, and the same failure recurs.

## Being on call sustainably
Reasonable rotations, handover notes, runbooks for common alerts, compensation, and a budget for reducing toil.

## Interview questions
<details><summary>Why mitigate before finding the root cause?</summary>

Users are suffering now; rolling back or failing over restores service quickly, and the root cause can be investigated calmly afterwards.

</details>
<details><summary>What makes a postmortem blameless?</summary>

It examines the conditions and system gaps that allowed the failure instead of assigning personal fault, encouraging honest detail.

</details>
<details><summary>What's the incident commander's main job?</summary>

Coordination and decisions: assigning work, keeping focus and communication flowing, not hands-on debugging.

</details>

## Takeaway
Clear roles, mitigate first, communicate often, and turn every incident into blameless learning with owned action items.
