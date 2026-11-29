---
title: Linux & Networking Essentials for System Design
group: Foundations
tone: concept
level: Beginner
tagline: Processes, file descriptors, ports, DNS, TLS and the commands you reach for when production misbehaves.
---
## Processes and resources
- Every service is a **process** with PID, memory, CPU time and **file descriptors** (open files *and* sockets). "Too many open files" = fd limit (`ulimit -n`) hit, common for proxies and WebSocket servers.
- **Signals**: `SIGTERM` asks a process to stop gracefully (finish requests); `SIGKILL` kills immediately. Containers and Kubernetes send SIGTERM first, then SIGKILL after a grace period, so handle SIGTERM.
- **Memory**: when a container exceeds its limit, the kernel's OOM killer terminates it (exit code 137).

## Networking you'll debug
| Concept | Why it matters |
|---|---|
| IP + port + protocol | a service listens on `0.0.0.0:8080` (all interfaces) vs `127.0.0.1` (only local; classic container bug) |
| DNS | service discovery inside clusters; TTL caching surprises |
| TCP handshake, keep-alive | connection reuse, load-balancer idle timeouts |
| TLS | certificates, expiry (a top cause of outages), SNI, mTLS between services |
| NAT, private subnets | how servers without public IPs reach the internet |
| Load balancer health checks | what marks an instance unhealthy |

## The toolkit
```bash
ss -tlnp                 # which process listens on which port
curl -v https://api.x.com/health   # full request/response, TLS details
dig api.x.com            # DNS resolution
top / htop ; free -m ; df -h        # CPU, memory, disk
journalctl -u myservice -f          # service logs (systemd)
strace -p <pid> ; lsof -p <pid>     # syscalls and open files
tcpdump -i any port 443             # packets (last resort)
```

## Interview questions
<details><summary>A container works locally but isn't reachable in the cluster. First thing to check?</summary>

Whether the app listens on 0.0.0.0 rather than 127.0.0.1, then the container/Service port mapping and network policies.

</details>
<details><summary>Why handle SIGTERM in your app?</summary>

So deploys and scale-downs drain in-flight requests and close connections cleanly before the forced SIGKILL.

</details>
<details><summary>What does exit code 137 usually mean?</summary>

The process was killed by SIGKILL, very often by the OOM killer for exceeding its memory limit.

</details>

## Takeaway
Know processes, signals, fds, ports, DNS and TLS, and keep a handful of commands ready; most "mysterious" outages end at one of them.
