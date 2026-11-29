# System Design Lab

**Learn system design the clear way, from your first C++ class to a production-ready full-stack project.**

🔗 **Live site:** https://system-design-lab-two.vercel.app

System Design Lab is a free, open learning path that covers the four kinds of system design asked about in interviews and needed on the job:

| Track | What you learn | Size |
|---|---|---|
| **LLD (Low-Level Design)** | OOP, UML, SOLID, all the classic design patterns, modern C++, concurrency and 25 machine-coding problems | 62 topics, every one with a runnable C++ program |
| **HLD (High-Level Design)** | scaling, databases, caching, queues, microservices, security, 30 real-world case studies | 85 topics, 12 hands-on projects |
| **AI System Design** | where AI fits in systems: RAG, vector search, LLM serving, agents and MCP, evals, guardrails, classic ML systems | 49 topics, 8 labs |
| **DevOps System Design** | containers, CI/CD, Kubernetes, Terraform, observability, SLOs, incidents, supply-chain security | 36 topics, 6 labs |
| **Capstone: SD Tutor** | one full-stack Next.js project that uses every track, planned phase by phase from requirements to launch and your interview story | 12 phases |

Everything is plain Markdown in this repo, rendered by a polished Next.js site with search, interactive labs and progress tracking.

---

## Why this exists

Most system design material is either a wall of theory or a pile of disconnected videos. This repo tries to be the thing in between:

- **Clear first.** Every topic opens with the idea in one line and a real-world analogy, then goes deeper: diagrams, trade-offs, pitfalls, interview questions and a takeaway.
- **Hands-on.** LLD ideas come with C++ programs you can compile and run. HLD, AI and DevOps come with project briefs that list a stack, libraries, milestones and a definition of done.
- **Connected.** Topics link to each other across tracks, and the capstone ties everything into one product you can show in interviews.
- **Beginner to advanced.** Each topic is tagged Beginner, Intermediate or Advanced, and a 23-week roadmap orders it all.

The LLD track follows the **Coder Army** LLD playlist. The HLD track merges the best of **Piyush Garg** and **Concept && Coding (Shrayansh)** and then expands on both. The AI, DevOps and capstone tracks are new.

---

## What a topic looks like

```text
## The idea in one line      → one sentence you could say in an interview
> analogy                    → a real-world picture that makes it stick
## Sections                  → how it works, ASCII diagrams, tables of trade-offs
## Interview questions       → expandable Q&A to test yourself
## Takeaway                  → the one thing to remember
+ code file (C++ / TS / YAML / Terraform) shown with syntax highlighting and a run command
+ optional interactive lab  → e.g. add servers to a consistent-hashing ring and watch keys move
```

---

## The website

Built with **Next.js 16 (App Router, static export)** and the **Klyro** design language: pitch-black surfaces, one colour per area, opposite-corner cards.

- **⌘K search** across the full text of all 244 topics
- **5 colour vibes + light mode** (Spectrum, Colorful Life, Minimal, Midnight, Klyro Classic), remembered with no flash on load
- **12 interactive labs:** consistent hashing, rate limiters, LRU cache, load balancers, circuit breaker, Bloom filter, Kafka partitions, quorum reads/writes, RAG retrieval, LLM batching and KV cache, deployment strategies, autoscaling
- **Progress tracking:** mark topics complete and tick project milestones (saved in your browser), with a dashboard and progress ring
- **Roadmap, Projects, Dashboard and Toolbox** pages
- Table of contents with scroll spy, ←/→ keyboard navigation, reading progress, smooth page transitions
- Responsive down to 320px, WCAG AA contrast in every theme, respects reduced motion

---

## Repository structure

```text
lld/          Low-Level Design (C++)
  1 oops · 2 uml diagrams · 3 Solid Principles · 4 design patterns · 5 LLD projects
  6 cpp essentials · 7 concurrency · 8 machine coding
hld/          High-Level Design
  1 fundamentals · 2 data and storage · 3 async and events · 4 microservices and resilience
  5 security · 6 case studies · 7 hands-on projects · 8 toolbox
aiSD/         AI System Design
  1 foundations · 2 retrieval · 3 serving · 4 agents · 5 quality and safety
  6 ml system design · 7 case studies · 8 hands-on labs · 9 toolbox
devopsSD/     DevOps System Design
  1 foundations · 2 delivery · 3 orchestration · 4 infrastructure · 5 reliability
  6 security · 7 case studies · 8 hands-on labs · 9 toolbox
capstone/     SD Tutor, the final project (plan · build · ship)
roadmap.md    23-week study plan
web/          the Next.js site that reads every folder above at build time
vercel.json   deployment config (builds web/ from the repo root)
```

Only files named `NN-something.md` become topics, so personal practice files in these folders never show up on the site.

---

## Quick start

### Read online
Open the [live site](https://system-design-lab-two.vercel.app) and follow the [roadmap](https://system-design-lab-two.vercel.app/roadmap/).

### Run the code
```bash
# any LLD program
g++ -std=c++17 "lld/4 design patterns/08-strategy.cpp" -o run && ./run

# the capstone's TypeScript domain model
node --experimental-transform-types "capstone/1 plan/02-domain-model-and-schema.ts"
```

### Run the site locally
```bash
cd web
npm install
npm run dev        # http://localhost:3000
npm run build      # static site in web/out
```

### Deploy your own copy
The repo includes `vercel.json`, so `vercel deploy --prod` from the repo root works. To import it on vercel.com instead, keep the root directory as the repo root; the build needs the note folders next to `web/`.

---

## The capstone: SD Tutor

The final project turns this site into a real product:

- **Accounts:** GitHub/Google sign-in, with progress synced across devices
- **AI tutor:** answers questions from these notes with citations (hybrid RAG over pgvector)
- **AI mock interviewer:** asks design questions and grades answers against rubrics, asynchronously
- **Production hardening:** rate limits, token quotas, caching, idempotency, retries and fallbacks
- **Shipping:** tests (unit, end-to-end, evals, load), observability with SLOs, CI/CD, deployment
- **Interview story:** design doc, STAR answers and resume bullets built from your own measurements

Stack: Next.js, TypeScript, Postgres + pgvector, Redis, BullMQ, Auth.js, the Anthropic SDK, Vercel. Start at [`capstone/1 plan/00-vision-and-requirements.md`](capstone/1%20plan/00-vision-and-requirements.md).

---

## Add or edit a topic

Create `<track>/<module>/NN-slug.md`:

```yaml
---
title: My Topic
group: Data & Storage          # sidebar group
tone: creational               # concept | creational | structural | behavioral | project | hld
level: Intermediate
tagline: One sentence shown on cards.
kind: concept                  # optional: project | case-study | toolbox | phase
difficulty: Intermediate       # optional, for projects
stack: TypeScript · Redis      # optional, for projects
---
```

- A sibling `NN-slug.cpp|ts|py|yaml|tf` is shown as the topic's code.
- `- [ ] step` task lists become saved milestone checklists.
- A ` ```viz hash-ring ` fence embeds an interactive lab (ids are in `web/components/labs/index.tsx`).
- Rebuild, and the topic appears in the sidebar, search, roadmap and dashboard automatically.

---

## Quality checks

- All 88 C++ programs compile with `-Wall -Wextra` and no warnings, and each has a `main()` demo.
- The capstone TypeScript type-checks with `--strict` and runs.
- The DevOps YAML configs parse; validate the Terraform lab with `terraform validate`.
- Every internal link across the 244 topics resolves.

---

## Credits

Inspired by and built while learning from **Coder Army** (Aditya Tandon), **Piyush Garg** and **Concept && Coding by Shrayansh Jain**. Explanations, code and projects here are written for this repo. Watch their playlists, they're excellent.

If this helps you, star the repo and share it with someone preparing for interviews. ⭐
