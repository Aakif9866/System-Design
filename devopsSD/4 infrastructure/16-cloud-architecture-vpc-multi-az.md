---
title: Cloud Architecture — VPCs, Multi-AZ & Multi-Region
group: Infrastructure
tone: hld
level: Intermediate
tagline: Networks, subnets and availability zones: the physical layout that decides how your system survives failures.
---
## Regions and availability zones
- **Region**: a geographic area (Mumbai, Frankfurt) with several **availability zones (AZs)**: separate data centres with independent power and networking, connected by fast links.
- Design for an AZ failing: run instances, databases and load balancers across **at least two (better three) AZs**.
- Multi-region adds protection against regional outages and lower latency for global users, at much higher complexity.

## A standard VPC layout
```text
 VPC 10.0.0.0/16 (one region)
  ├─ public subnets (per AZ):  load balancers, NAT gateways
  ├─ private subnets (per AZ): app servers / Kubernetes nodes (no public IPs; egress via NAT)
  └─ data subnets (per AZ):    databases, caches (reachable only from app subnets)
 security groups: LB → app :8080 ; app → db :5432 ; nothing else
```
- Private by default; only load balancers are public.
- **Security groups** (stateful, per resource) + network ACLs (stateless, per subnet).
- **VPC endpoints / private links** keep traffic to cloud services (S3, DynamoDB) off the internet.
- **Peering / Transit Gateway** connect VPCs and on-prem networks.

## Multi-AZ building blocks
Load balancers across AZs, autoscaling groups/node groups spanning AZs, managed databases with a synchronous standby in another AZ (automatic failover), replicated caches, object storage (already multi-AZ).

## Multi-region patterns
Backup-and-restore (cheapest, slowest) → pilot light → warm standby → active-active (fastest recovery, hardest data story). See the DR topic for RPO/RTO.

## Interview questions
<details><summary>Why put app servers in private subnets?</summary>

They aren't directly reachable from the internet, shrinking the attack surface; only the load balancer is public.

</details>
<details><summary>What does multi-AZ protect against, and what not?</summary>

A single data centre failure; not a full regional outage, bad deploys or data corruption (those need multi-region, safe releases and backups).

</details>
<details><summary>Why is NAT gateway cost a common surprise?</summary>

All outbound traffic from private subnets (including to cloud APIs) is charged per GB through NAT unless you use VPC endpoints.

</details>

## Takeaway
Private subnets by default, everything spread across AZs, least-privilege security groups, and multi-region only when RTO/RPO or latency demand it.
