---
title: The Twelve-Factor App
group: Foundations
tone: concept
level: Beginner
tagline: Twelve rules that make services easy to deploy, scale and operate anywhere.
---
## The factors, grouped
### Code and dependencies
1. **Codebase**: one repo per app, many deploys (dev, staging, prod).
2. **Dependencies**: declared explicitly (lockfiles), never assumed on the host.

### Configuration and services
3. **Config** in the environment, not in code (URLs, credentials, feature flags).
4. **Backing services** (DB, cache, queue) are attached resources swapped by config.

### Build and run
5. **Build, release, run** are separate stages; a release = build + config, immutable and versioned.
6. **Processes** are stateless; state lives in backing services.
7. **Port binding**: the app serves HTTP itself on a port.
8. **Concurrency**: scale out by running more processes.
9. **Disposability**: fast startup, graceful shutdown on SIGTERM.

### Operations
10. **Dev/prod parity**: keep environments as similar as possible (containers help).
11. **Logs** as event streams to stdout; the platform collects them.
12. **Admin processes** (migrations, scripts) run as one-off processes with the same code and config.

## Why it matters for system design
Stateless, disposable, config-driven processes are exactly what load balancers, autoscalers and Kubernetes expect. Violations show up as "sticky sessions", "works on my machine", and painful deploys.

## Interview questions
<details><summary>Why keep config out of the code?</summary>

The same build can run in every environment, secrets aren't committed, and changing config doesn't need a rebuild.

</details>
<details><summary>What does "disposability" enable?</summary>

Fast scaling, safe deploys and quick recovery, because processes can start quickly and stop gracefully at any time.

</details>
<details><summary>Why write logs to stdout?</summary>

The platform (Docker, Kubernetes, a log agent) collects and routes them centrally; the app shouldn't manage log files.

</details>

## Takeaway
Stateless, config-driven, disposable processes with explicit dependencies and stdout logs are the foundation every deployment platform assumes.
