---
title: JWT vs Session IDs
group: Security
tone: hld
level: Intermediate
tagline: Stateful sessions vs self-contained tokens — structure, trade-offs and how to handle JWT's security challenges.
source: Shrayansh · JWT Explained, JWT vs SessionID
---
## Session-based auth (stateful)
```text
 login → server creates session {id: "abc", user: 42} in Redis/DB
       → Set-Cookie: session_id=abc; HttpOnly; Secure; SameSite
 each request → cookie → server looks up "abc" → user 42
 logout → delete session (instantly effective)
```
✅ Easy revocation, tiny cookie, server controls everything. ❌ Every request hits the session store; all servers need shared storage (sticky sessions or Redis).

## JWT (JSON Web Token) — stateless
`xxxxx.yyyyy.zzzzz` = **header.payload.signature**, each Base64URL-encoded.
```text
 Header:    {"alg": "RS256", "typ": "JWT"}
 Payload:   {"sub": "42", "role": "admin", "iat": 1764400000, "exp": 1764400900}
 Signature: RS256( base64(header) + "." + base64(payload), privateKey )
```
- The server **verifies the signature** — no DB lookup needed. Any service with the public key can verify (great for microservices).
- The payload is **encoded, not encrypted** — anyone can read it. Never put secrets in it.
- **HS256** (shared secret HMAC) vs **RS256/ES256** (private key signs, public key verifies — preferred across services).

## Head to head
| | Session | JWT |
|---|---|---|
| State | server-side | in the token (client-side) |
| Scaling | needs shared store | stateless, any server verifies |
| Revocation | instant (delete session) | hard — valid until `exp` |
| Size | small id | larger (claims + signature) |
| Best for | classic web apps | APIs, mobile, microservices, SSO |

## JWT security challenges & fixes
| Challenge | Handling |
|---|---|
| **Can't revoke** a stolen token | short-lived access tokens (5–15 min) + refresh tokens; a **denylist** of `jti` for emergencies; rotate keys |
| **Token theft (XSS)** if stored in localStorage | store in `HttpOnly; Secure; SameSite` cookies; or keep access token in memory |
| **CSRF** if stored in cookies | `SameSite=Lax/Strict`, CSRF tokens |
| **`alg: none` / algorithm confusion** attacks | whitelist algorithms server-side; never trust the header blindly |
| **Weak HS256 secrets** | long random secrets or use RS256 |
| **Stale claims** (role changed) | short expiry; re-check critical permissions |
| Always validate | signature, `exp`, `nbf`, `iss`, `aud` |

**Refresh token rotation:** each refresh returns a new refresh token and invalidates the old; reuse of an old one signals theft → revoke the whole family.

## Interview questions
<details><summary>What's the main weakness of JWTs?</summary>

They can't be revoked before expiry without extra state; mitigate with short lifetimes, refresh tokens and a denylist.

</details>
<details><summary>Where should a browser app store tokens?</summary>

Prefer HttpOnly, Secure, SameSite cookies (not readable by JavaScript) and add CSRF protection.

</details>
<details><summary>HS256 vs RS256?</summary>

HS256 uses one shared secret; RS256 signs with a private key and verifies with a public key, better across many services.

</details>

## Takeaway
Sessions are simple and revocable; JWTs are stateless and microservice-friendly. With JWTs: short expiry, refresh rotation, HttpOnly cookies, strict validation.
