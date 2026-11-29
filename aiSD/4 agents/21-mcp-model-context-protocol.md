---
title: MCP (Model Context Protocol)
group: Agents
tone: behavioral
level: Intermediate
tagline: A standard plug for connecting models to tools and data: servers, clients, transports and security.
---
## The idea in one line
**MCP is an open protocol that lets any AI application (client) connect to any tool/data provider (server) in a standard way, instead of writing a custom integration for every pair.**

> USB-C for AI apps: one port, many devices.

## Pieces
```text
 Host app (IDE, chat app, agent) ── MCP client ──(stdio for local, HTTP for remote)──▶ MCP server (GitHub, Postgres, Jira, your API)
 server exposes:  tools      → actions the model can call (create_issue, run_query)
                  resources  → data the app can read (files, records)
                  prompts    → reusable prompt templates
```
- **Transports**: stdio (local process) or streamable HTTP (remote, with OAuth).
- Write one MCP server for your internal API and every MCP-capable client (Claude apps, IDEs, agent frameworks, API connectors) can use it.

## System design angle
- MCP servers are just services: deploy, version, monitor, rate limit them like any API.
- **Authentication**: remote servers use OAuth; the server should act with the end user's permissions.
- **Tool overload**: connecting 20 servers can mean hundreds of tools; use tool search/deferred loading or curate per use case.

## Security
- Tool descriptions and results are **untrusted input** to the model (prompt injection via a malicious server or poisoned data).
- Only connect servers you trust; pin versions; review requested scopes.
- Least privilege per server; human approval for destructive tools; log every call.

## Interview questions
<details><summary>What problem does MCP solve?</summary>

The N×M integration problem: without a standard, every AI app needs custom code for every tool; MCP makes integrations reusable across clients.

</details>
<details><summary>Tools vs resources in MCP?</summary>

Tools are actions the model invokes; resources are data the application can read and supply as context.

</details>
<details><summary>Why is a third-party MCP server a security risk?</summary>

Its tool descriptions and outputs flow into the model's context and can carry injected instructions; it may also request broad data access.

</details>

## Takeaway
MCP standardises how models reach tools and data. Treat MCP servers as services with auth, limits and monitoring, and their content as untrusted.
