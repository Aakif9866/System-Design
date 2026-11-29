---
title: Chaos Engineering & Game Days
group: Reliability
tone: creational
level: Advanced
tagline: Break things on purpose, in a controlled way, to find weaknesses before real outages do.
---
## The idea in one line
**Run controlled experiments that inject failures (kill instances, add latency, drop a dependency) to verify the system degrades the way you designed.**

## The experiment method
1. Define **steady state** (e.g. checkout success rate ≥ 99.5%, p95 < 400 ms).
2. Hypothesis: "If one AZ's app nodes die, steady state holds."
3. Inject the failure with a limited **blast radius** (staging first, then a small % of prod).
4. Observe; abort automatically if steady state breaks badly.
5. Fix what you learned; automate the experiment to run regularly.

## Failure types to test
Instance/pod termination, AZ loss, dependency latency and errors (database slow, payment API 500s), network partitions, DNS failure, disk full, clock skew, certificate expiry, region failover, bad config push.

## Tools
Chaos Monkey (instances), Gremlin, AWS Fault Injection Service, Chaos Mesh / LitmusChaos (Kubernetes), Toxiproxy (network faults in tests).

## Game days
Scheduled team exercises simulating a major incident ("the primary database region is gone"): test runbooks, alerts, roles and communication, not just software.

## Interview questions
<details><summary>Isn't breaking production irresponsible?</summary>

Uncontrolled outages are worse. Chaos engineering starts in staging, limits blast radius, has abort conditions, and finds weaknesses on your schedule rather than at 3 a.m.

</details>
<details><summary>What do you verify when injecting dependency latency?</summary>

That timeouts, retries with backoff, circuit breakers and fallbacks behave as designed and the service degrades gracefully.

</details>
<details><summary>What is a game day?</summary>

A planned exercise where the team responds to a simulated major failure to test systems, runbooks and incident processes.

</details>

## Takeaway
Hypothesis-driven, blast-radius-limited failure experiments plus regular game days turn assumed resilience into verified resilience.
