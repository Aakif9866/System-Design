---
title: "Phase 11 — Launch, Postmortem Drill & Your Interview Story"
group: Ship
tone: creational
level: Advanced
kind: phase
tagline: Launch to real users, rehearse an incident, write the design doc, and turn the project into interview answers and resume bullets.
---
## Launch checklist
- [ ] Production smoke test of every journey (sign in, browse, search, tutor, interview, delete account)
- [ ] Error tracking, dashboards and alerts verified by triggering a test alert
- [ ] Privacy policy and terms page; data export and deletion working
- [ ] Rate limits and AI quotas set for launch traffic; budget alerts on
- [ ] Feature flags ready to disable AI features instantly
- [ ] Status page or announcement channel for incidents
- [ ] Invite 10–20 learners (friends, communities); collect feedback in-app

## Postmortem drill
Simulate an incident: block the AI provider or fill the worker queue with failing jobs during a quiet hour. Respond as incident commander, mitigate (flags, fallbacks), then write a blameless postmortem with timeline, impact, contributing factors and action items. Interviewers love a real story.

## Write the design document
A 4–6 page doc you can share: problem and users, requirements, estimates, architecture diagram, data model, key flows, AI design (RAG, grader, evals, guardrails), reliability (SLOs, degradation), security/privacy, cost, trade-offs and what you'd do at 100× scale. Publish it with the repo README and a short demo video.

## Your interview story (STAR)
Prepare answers built from real numbers you measured:
- **"Tell me about a project you're proud of."** Situation (learners need grounded answers and practice), Task (build SD Tutor end to end), Action (hybrid RAG, async rubric grading, quotas, evals, CI/CD), Result (recall@6, grader agreement, p95 latency, cost per user, users onboarded).
- **"A hard technical problem."** e.g. retrieval quality (chunking + hybrid + RRF moved recall from X% to Y%), or a race condition fixed with optimistic locking.
- **"A trade-off you made."** Managed platforms vs Kubernetes; pgvector vs a dedicated vector DB; most capable model at lower effort vs a cascade.
- **"A failure."** The postmortem drill: what broke, how you mitigated, what you changed.
- **"How would it scale 100×?"** Read replicas and connection pooling, cache popular tutor answers, a dedicated vector store if chunks explode, separate worker pools per job type, gateway with model routing, multi-region read paths.

## Resume / portfolio bullets (fill in your numbers)
- Built SD Tutor, a full-stack Next.js/TypeScript learning platform with an AI tutor (hybrid RAG over ~3,000 chunks, recall@6 = __%) and an async rubric-based interview grader (__% agreement with human labels).
- Designed a resilient AI layer: token quotas, retries, circuit breaker and tested fallbacks, holding AI cost to $__ per active user per month.
- Shipped with CI/CD (preview environments, e2e and AI eval gates), OpenTelemetry tracing and SLO burn-rate alerting (p95 first token __ s).

## Checklist
- [ ] Launch checklist complete and first external users onboarded
- [ ] Postmortem drill run and written up
- [ ] Design document published with diagrams and measured numbers
- [ ] README with architecture, setup, demo video and screenshots
- [ ] STAR answers written for the five questions above
- [ ] Resume bullets filled with real metrics
- [ ] Mock interview: walk a friend through the design in 20 minutes

## Done when
Real people use SD Tutor, you've handled (a drill of) an incident, and you can explain every design decision, with numbers, in an interview.

Related: [Incident management](/devops/21-incident-management-postmortems/) · [System design patterns cheat sheet](/hld/42-system-design-patterns-cheatsheet/) · [Scope of AI](/ai/01-scope-of-ai-in-system-design/)
