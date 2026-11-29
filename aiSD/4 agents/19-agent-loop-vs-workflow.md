---
title: Agents vs Workflows
group: Agents
tone: behavioral
level: Intermediate
tagline: When to hard-code the steps and when to let the model decide: the agent loop, stopping conditions and hosting choices.
---
## Three tiers (choose the simplest that works)
| Tier | Who decides the steps | Example |
|---|---|---|
| **Single call** | nobody, one request | classify a ticket, summarise a doc |
| **Workflow** | your code (fixed graph) | retrieve → draft → check policy → format |
| **Agent** | the model, in a loop with tools | "investigate why checkout errors spiked and open a fix PR" |

## The agent loop
```text
 while not done and within budget:
     response = model(messages, tools)
     if response asks for tools: run them, append results
     else: done (final answer)
```
Agents shine when steps can't be known in advance. They cost more, take longer and fail in more creative ways.

## Should this be an agent? Check all four
- **Complexity**: multi-step and hard to specify up front?
- **Value**: worth the extra cost/latency?
- **Viability**: is the model actually good at this task?
- **Cost of error**: can mistakes be caught and undone (tests, review, rollback)?
Any "no" → use a workflow or single call.

## Workflow patterns
Prompt chaining (step outputs feed the next), routing (classify then dispatch), parallelisation (split work, aggregate), evaluator–optimiser (generate, critique, revise), orchestrator–workers (planner splits tasks for sub-calls).

## Running agents in production
- **Budgets**: max turns, tokens, wall-clock; give the model a task budget so it paces itself.
- **Context management**: long loops fill the context; clear old tool results, compact, or store notes in memory.
- **Durability**: long tasks need checkpoints (resume after crashes) and an event log for debugging.
- **Hosting options**: write the loop yourself on the Messages API, use an SDK's tool runner, or use a managed agent service where the provider runs the loop and a sandbox for tools (e.g. Anthropic's Managed Agents).

## Interview questions
<details><summary>When would you avoid an agent?</summary>

When the steps are known (use a workflow), when errors are costly and hard to detect, or when latency and cost budgets are tight.

</details>
<details><summary>How do you keep an agent from running forever?</summary>

Hard limits on turns, tokens and time, a task budget the model can see, and clear stopping criteria in the prompt.

</details>
<details><summary>What's the evaluator–optimiser pattern?</summary>

One call produces an answer, another critiques it against criteria, and the first revises until it passes or a limit is hit.

</details>

## Takeaway
Single call → workflow → agent, in that order. If you build an agent, give it budgets, context management, durability and observability.
