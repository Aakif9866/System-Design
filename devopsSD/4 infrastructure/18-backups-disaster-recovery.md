---
title: Backups & Disaster Recovery
group: Infrastructure
tone: hld
level: Intermediate
tagline: RPO and RTO, the 3-2-1 rule, restore drills, and DR strategies from backup-restore to active-active.
---
## Two numbers drive everything
- **RPO (Recovery Point Objective)**: how much data you can afford to lose (last 5 minutes? last 24 hours?).
- **RTO (Recovery Time Objective)**: how long until service is back.

## Backups
- **3-2-1 rule**: 3 copies, on 2 different media/services, 1 off-site (another region/account).
- **Immutable / air-gapped** backups protect against ransomware and accidental deletion (object lock, separate account).
- Databases: automated snapshots + **point-in-time recovery** (continuous WAL/binlog archiving) for small RPO.
- Back up what's hard to recreate: databases, object storage (versioning), Terraform state, secrets, etcd.
- **A backup you haven't restored is a hope, not a backup**: schedule restore drills and measure restore time.

## DR strategies
| Strategy | RPO / RTO | Cost |
|---|---|---|
| Backup & restore in another region | hours / hours–day | lowest |
| Pilot light (core data replicated, minimal infra off) | minutes / tens of minutes | low |
| Warm standby (scaled-down full copy running) | seconds–minutes / minutes | medium |
| Active-active multi-region | ~0 / ~0 | highest; hardest data consistency |

## Runbooks and game days
Write DR runbooks (who declares disaster, DNS failover steps, data promotion), automate them where possible, and rehearse on a schedule.

## Interview questions
<details><summary>RPO vs RTO?</summary>

RPO is the maximum acceptable data loss measured in time; RTO is the maximum acceptable downtime.

</details>
<details><summary>Why are replicas not backups?</summary>

Replication copies mistakes too: a bad migration or deletion propagates instantly. Backups with point-in-time recovery let you go back before the error.

</details>
<details><summary>How do you know backups work?</summary>

Regular automated restore tests into an isolated environment, validating data and measuring restore time against RTO.

</details>

## Takeaway
Set RPO/RTO per system, follow 3-2-1 with immutable copies, use point-in-time recovery, and rehearse restores and failovers regularly.
