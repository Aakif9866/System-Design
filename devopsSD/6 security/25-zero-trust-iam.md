---
title: Zero Trust & Identity and Access Management
group: Security
tone: hld
level: Intermediate
tagline: Never trust the network: authenticate every request, grant least privilege, and audit everything.
---
## The idea in one line
**Zero trust means no request is trusted because of where it comes from (inside the VPN or cluster); every user, service and device is authenticated and authorised every time.**

## Pillars
| Pillar | In practice |
|---|---|
| Strong identity for people | SSO (OIDC/SAML), MFA/passkeys, device posture checks |
| Strong identity for workloads | service accounts, workload identity, **mTLS** between services (service mesh, SPIFFE/SPIRE) |
| Least privilege | narrow IAM roles per service; just-in-time elevated access with expiry and approval |
| Micro-segmentation | network policies / security groups allow only required paths |
| Continuous verification | short-lived tokens, re-authentication for sensitive actions |
| Audit | centralised logs of who did what, when (CloudTrail, k8s audit logs) |

## IAM design tips
- Roles per service and environment; no shared "admin" credentials.
- Humans use SSO into roles; break-glass accounts are monitored and rarely used.
- Policies as code (Terraform), reviewed; periodic access reviews remove unused permissions.
- Prefer identity-aware proxies (BeyondCorp-style, Cloudflare Access, Tailscale) over flat VPN access to internal tools.

## Interview questions
<details><summary>What's wrong with "trusted internal network" security?</summary>

Once an attacker gets inside (phishing, a vulnerable service) they can move laterally freely; zero trust contains them by authenticating and authorising every hop.

</details>
<details><summary>How do services authenticate to each other?</summary>

mTLS with workload identities (often via a service mesh or SPIFFE), plus authorisation policies on which service may call which.

</details>
<details><summary>What is just-in-time access?</summary>

Granting elevated permissions only when needed, for a limited time, with approval and audit, instead of standing admin rights.

</details>

## Takeaway
Authenticate every human and workload, grant the least privilege for the shortest time, segment networks, and audit everything.
