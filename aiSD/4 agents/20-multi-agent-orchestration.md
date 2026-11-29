---
title: Multi-Agent Orchestration
group: Agents
tone: behavioral
level: Advanced
tagline: Lead agents, sub-agents and parallel workers: when splitting work helps, and the cost of coordination.
---
## Why more than one agent
- **Context isolation**: a sub-agent reads 200 pages and returns a 1-page summary, keeping the lead's context clean.
- **Parallelism**: research 10 sources at once.
- **Specialisation**: different prompts/tools/models per role (a cheap model for bulk reading, a capable one for synthesis).

## Common topologies
```text
 Orchestrator–workers          Pipeline                     Debate / review
 lead ─┬─ worker A            researcher → writer → editor  author ⇄ reviewer (until approved)
       ├─ worker B
       └─ worker C ─▶ lead synthesises
```

## Costs and failure modes
- Token usage multiplies (each agent has its own context); often several times a single agent.
- **Lossy handoffs**: summaries drop the detail that mattered.
- Coordination bugs: duplicated work, conflicting edits, sub-agents drifting off-task.
- Harder to debug: you need a trace across agents.

## Design guidelines
- Start with one agent; split only where context or parallelism clearly limits you.
- Give each sub-agent a **precise brief** (goal, scope, output format, what not to do) and a budget.
- Have workers return **structured results with sources**, not prose.
- Use a cheaper model for reading-heavy workers, a capable one for planning and synthesis.
- Keep shared state in one place (task board, files) rather than chat between agents.

## Interview questions
<details><summary>When does a multi-agent design beat a single agent?</summary>

When the work fans out into independent, reading-heavy sub-tasks whose raw material would overflow one context, or when parallelism cuts wall-clock time meaningfully.

</details>
<details><summary>What's the main risk of sub-agents?</summary>

Lossy summaries and coordination overhead: important details are dropped at handoffs, and token costs multiply.

</details>
<details><summary>How do you keep sub-agents on task?</summary>

Narrow briefs with explicit scope and output schemas, budgets, and a lead that validates results.

</details>

## Takeaway
Split work across agents for context isolation and parallelism, not by default; brief precisely and return structured results.
