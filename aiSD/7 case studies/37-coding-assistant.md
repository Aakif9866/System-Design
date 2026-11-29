---
title: Design an AI Coding Assistant
group: Case Studies
tone: project
level: Advanced
tagline: Inline completions in milliseconds and agentic multi-file changes: context retrieval, sandboxes and safety.
kind: case-study
---
## Two products in one
| Inline completion | Agentic tasks ("fix this bug", "add an endpoint") |
|---|---|
| < 300 ms, fires on every pause in typing | seconds to minutes, multi-step |
| small, fast model; short context | capable model with tools (read files, search, edit, run tests) |
| debounce, cancel stale requests aggressively | sandboxed execution, user approval for risky actions |

## Context is everything
```text
 inline: current file around cursor + open tabs + recently edited snippets + imports/symbols (≤ a few k tokens)
 agent:  repo map (file tree, symbols), code search (grep + embeddings), relevant files read on demand via tools
```
Index the repo locally or server-side (symbol graph, embeddings) and update incrementally on save.

## Agent loop for code changes
plan → search/read relevant files → edit → run build/tests/linters in a sandbox → read failures → fix → present a diff for review. Tests are the agent's eval: they make errors cheap to catch, which is why coding is a great fit for agents.

## Platform concerns
- **Latency**: edge regions, streaming, speculative/cached completions, cancellation of outdated requests.
- **Privacy**: customer code never used for training without consent; enterprise options for retention and region; secrets scanning.
- **Safety**: sandbox command execution; never run destructive commands or push without approval; treat repo text (READMEs, comments) as untrusted input.
- **Quality metrics**: completion acceptance rate, retained code after N minutes, task success on benchmark repos, test pass rate.

## Interview questions
<details><summary>Why use different models for completions and agent tasks?</summary>

Completions need very low latency and run constantly (small fast model); agent tasks need reasoning and tool use (larger model), at far lower frequency.

</details>
<details><summary>How does the assistant find relevant code in a large repo?</summary>

A repo index (symbols, references, embeddings) plus search tools the agent calls to read only the files it needs.

</details>
<details><summary>Why are coding agents more reliable than many other agents?</summary>

Compilers, tests and linters give fast, objective feedback, so the agent can detect and fix its own mistakes before a human reviews.

</details>

## Takeaway
Fast small models for inline completion, tool-using capable models for tasks, rich repo context retrieval, sandboxes, and tests as the feedback loop.
