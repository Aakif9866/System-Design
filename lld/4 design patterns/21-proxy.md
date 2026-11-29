---
title: Proxy Pattern
group: Structural Patterns
tone: structural
level: Intermediate
tagline: A stand-in object that controls access to the real one — for laziness, security or remoteness.
source: Coder Army · Lecture 21
---
## The idea in one line
**A proxy has the same interface as the real object and sits in front of it, deciding when and how to forward calls.**

> A cheque is a proxy for cash in your bank account. Same purpose, but the bank adds checks (signature, balance) before money actually moves.

## Three common proxies

### 1. Virtual proxy — lazy loading
Creating the real object is expensive (loading a 50 MB image). The proxy creates it **only when first needed**.

### 2. Protection proxy — access control
Checks permissions before forwarding: only premium users can `download()`.

### 3. Remote proxy — hides the network
The client calls `service.getData()` like a local call; the proxy turns it into a network request (RPC/gRPC stubs work exactly like this).

Others you'll hear: **caching proxy** (memoise results), **logging proxy**, **smart reference** (ref counting — `shared_ptr` is one!).

```text
 Client ──▶ <<interface>> Image ◁── RealImage (expensive)
                              ◁── ImageProxy ◆──▶ RealImage (created lazily)
```

## Proxy vs Decorator vs Adapter
| | Interface | Purpose |
|---|---|---|
| Proxy | same | control access |
| Decorator | same | add behaviour |
| Adapter | different | translate |

## When to use
Lazy initialisation, access control, caching, rate limiting, logging, remote services. In HLD, **reverse proxies** (Nginx) are the same idea at the network level.

## Interview questions
<details><summary>Name three kinds of proxy.</summary>

Virtual (lazy loading), protection (access control), remote (hides network calls). Also caching and logging proxies.

</details>
<details><summary>Is std::shared_ptr a proxy?</summary>

Yes, a smart-reference proxy: it looks like a pointer and adds reference counting.

</details>
<details><summary>Proxy vs reverse proxy in HLD?</summary>

Same idea at network level: Nginx sits in front of servers and controls access, caching and routing.

</details>

## Takeaway
A proxy looks exactly like the real thing, but gets a say before the real thing is touched.
