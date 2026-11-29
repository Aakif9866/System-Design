---
title: OAuth 2.0 (and OpenID Connect)
group: Security
tone: hld
level: Intermediate
tagline: Let an app access your data on another service without ever giving it your password.
source: Shrayansh · OAuth 2.0 Explained with API Request and Response
---
## The problem
A photo-printing app wants your Google Photos. Giving it your Google password = it can do *anything*, forever. OAuth gives it a **limited, revocable token** instead.

## Roles
| Role | Example |
|---|---|
| **Resource owner** | you |
| **Client** | the printing app |
| **Authorization server** | Google's login/consent server — issues tokens |
| **Resource server** | Google Photos API — accepts tokens |

## Authorization Code flow (+ PKCE) — the one to know
```text
 1. App → browser redirect:
    GET https://accounts.google.com/o/oauth2/auth?response_type=code
        &client_id=print-app&redirect_uri=https://print.app/callback
        &scope=photos.read&state=xyz&code_challenge=<hash(verifier)>
 2. You log in at Google and approve "read your photos"
 3. Google → redirect: https://print.app/callback?code=AUTH_CODE&state=xyz
 4. App backend → POST /token  {code, client_id, client_secret / code_verifier, redirect_uri}
 5. Google → { "access_token": "ya29...", "expires_in": 3600,
               "refresh_token": "1//0g...", "token_type": "Bearer", "scope": "photos.read" }
 6. App → GET https://photoslibrary.googleapis.com/v1/mediaItems
          Authorization: Bearer ya29...
```
- The **code** travels through the browser; the **token** is fetched server-to-server → tokens aren't exposed in URLs.
- **PKCE** (code_verifier/challenge) protects mobile/SPA apps that can't keep a client secret — now recommended for everyone.
- **state** prevents CSRF on the callback.

## Tokens
- **Access token** — short-lived (minutes–1 h), sent with each API call. Often a JWT.
- **Refresh token** — long-lived, used to get new access tokens without re-login; store securely; can be revoked.
- **Scopes** — limit what the token can do (`photos.read`, not `photos.delete`).

## Other grant types
- **Client credentials** — machine-to-machine (service A calls service B, no user).
- **Device code** — TVs/CLIs ("go to google.com/device and enter ABCD").
- ~~Implicit~~ and ~~password~~ grants — deprecated.

## OAuth vs OpenID Connect
OAuth 2.0 is **authorization** ("this app may read photos"). **OIDC** adds **authentication** on top: an **ID token** (a JWT with `sub`, `email`, `name`) that says *who* the user is. "Sign in with Google" = OIDC.

## Interview questions
<details><summary>Why exchange a code for a token instead of returning the token directly?</summary>

The code travels through the browser; the token is fetched server-to-server, keeping it out of URLs and history.

</details>
<details><summary>What does PKCE protect against?</summary>

Interception of the authorization code by a malicious app, for clients that can't keep a secret.

</details>
<details><summary>OAuth vs OpenID Connect?</summary>

OAuth is authorization (access to resources); OIDC adds authentication with an ID token describing the user.

</details>

## Takeaway
OAuth = delegated, scoped, revocable access via tokens; use Authorization Code + PKCE; add OIDC when you need login.
