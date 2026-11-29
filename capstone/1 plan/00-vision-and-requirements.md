---
title: "Phase 0 — Vision, Users & Requirements"
group: Plan
tone: creational
level: Advanced
kind: phase
tagline: Define SD Tutor: who it's for, what v1 must do, what it won't do yet, and how you'll know it works.
---
## The product in one paragraph
**SD Tutor** turns this study site into a full-stack web app: learners sign in, track progress across devices, ask an AI tutor questions answered from these notes with citations, and practise mock system-design interviews graded against a rubric. You build it with Next.js and TypeScript, using everything from the LLD, HLD, AI and DevOps tracks.

## Users and jobs to be done
| User | Job |
|---|---|
| Learner preparing for interviews | "Explain this concept simply, with examples, from trusted notes" |
| Learner practising | "Give me a design question, judge my answer, tell me what I missed" |
| Learner tracking progress | "Remember what I finished and what to do next, on any device" |
| You (admin) | "Re-import notes when I add topics; watch cost and quality" |

## Functional requirements (v1)
1. Sign in with GitHub or Google.
2. Browse all topics; full-text search; mark topics complete; tick project milestones (synced to the account).
3. **AI tutor**: chat that answers from the notes with citations to topic pages; follow-up questions; streaming.
4. **Mock interviewer**: pick a topic (e.g. "Design a URL shortener"), get a question, submit an answer, receive rubric-based feedback and a score; history of attempts.
5. Admin: re-ingest notes; usage and cost dashboard.

## Non-functional requirements
| Quality | Target |
|---|---|
| Latency | pages < 1 s (static/ISR), tutor first token < 2 s, grading < 30 s (async OK) |
| Availability | 99.5% monthly for the web app |
| Cost | AI spend per active user per month capped (e.g. daily token quota per user) |
| Security | OAuth only, per-user data isolation, no secrets in the client, prompt-injection-safe tools |
| Privacy | users can export and delete their data |
| Quality | tutor answers grounded in notes (eval-measured), grader agrees with your own judgement on a labelled set |

## Out of scope for v1 (write it down!)
Payments, mobile apps, real-time collaboration, voice interviews, custom user-uploaded documents. Listing them prevents scope creep.

## Success metrics
Weekly active learners, topics completed per learner, tutor answer helpfulness (thumbs up rate), retrieval recall@6 on the golden set, mock interview completion rate, AI cost per active user.

## Checklist
- [ ] Write a one-page product brief (problem, users, v1 scope, out of scope)
- [ ] List functional requirements as user stories with acceptance criteria
- [ ] Set numeric non-functional targets (latency, availability, cost per user)
- [ ] Define success metrics and how each will be measured
- [ ] Sketch the main screens on paper: home, topic, tutor chat, interview, dashboard
- [ ] Decide the 3 riskiest assumptions and how phases will test them early

## Done when
Someone else can read your brief and know exactly what v1 does, what it doesn't, and how success is measured.
