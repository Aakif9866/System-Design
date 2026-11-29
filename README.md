# System Design Lab

Beginner → advanced notes for **LLD (in C++)**, **HLD**, **AI system design** and **DevOps system design**, a capstone project planned to the last step, and a Next.js site that renders it all.

```
lld/        62 topics  OOP, UML, SOLID, patterns, C++ essentials, concurrency, machine coding   (every topic has C++)
hld/        85 topics  fundamentals → data → async → microservices → security → case studies,
                       + 12 hands-on web projects and a toolbox
aiSD/       49 topics  scope of AI, RAG, LLM serving, agents & MCP, evals & safety, classic ML, case studies, 8 labs
devopsSD/   36 topics  containers, CI/CD, Kubernetes, Terraform, SRE, security, case studies, 6 labs (YAML/HCL)
capstone/   12 phases  SD Tutor: a full-stack Next.js app using every track, from requirements to launch
roadmap.md            23-week study plan linking every topic
web/                  Next.js 16 static site (Klyro theme) that reads all of the above at build time
```

Your own practice files (e.g. `lld/3 Solid Principles/1_SRP/*.cpp`, `intro.txt`) are left untouched; only files named `NN-something.md` become topics.

## Run the code

```bash
g++ -std=c++17 "lld/4 design patterns/08-strategy.cpp" -o run && ./run
node --experimental-transform-types "capstone/1 plan/02-domain-model-and-schema.ts"
```

## Run the site

```bash
cd web
npm install
npm run dev        # http://localhost:3000
npm run build      # static site in web/out (host anywhere)
```

Site features: ⌘K full-text search, 5 colour vibes + light mode (◐), track tabs, table of contents with scroll spy, ←/→ topic navigation, 12 interactive labs, project checklists saved as you tick them, and Roadmap / Projects / Dashboard / Toolbox pages. Progress is stored in your browser.

## Add a topic

Create `<track folder>/<module>/NN-slug.md` with frontmatter and optionally a sibling `NN-slug.cpp|ts|py|yaml|tf`:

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

- Markdown task lists (`- [ ] step`) become persistent checklists.
- A ` ```viz hash-ring ` fence embeds an interactive lab (ids in `web/components/labs/index.tsx`).
- Rebuild and the topic appears automatically.

## Verification status

All 88 C++ programs compile with `-Wall -Wextra` and no warnings, the capstone TypeScript type-checks and runs, and the YAML configs parse. The Terraform lab file (`devopsSD/8 hands-on labs/35-*.tf`) hasn't been validated (no Terraform on this machine); run `terraform validate` once you install it.
