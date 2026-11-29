---
title: "Phase 5 — Authentication, Accounts & Progress Sync"
group: Build
tone: creational
level: Advanced
kind: phase
tagline: OAuth sign-in, per-user progress and milestones in Postgres, and a migration from localStorage.
---
## Goal
Users sign in with GitHub or Google, and their completed topics and project milestones follow them across devices.

## Design
```text
 Auth.js (GitHub + Google providers) → users/accounts/sessions tables (Drizzle adapter)
 middleware: protect /api/progress, /api/tutor, /api/interviews ; public pages stay public
 POST /api/progress/topics/{topicId}   {completed: true|false}     (idempotent PUT semantics)
 POST /api/progress/tasks/{topicId}/{index} {done: true|false}
 first sign-in: client sends localStorage progress → server merges (union) → localStorage cleared
 dashboard reads progress from the DB (server component), optimistic UI updates on toggles
```

## Security checklist
- Session cookies: HttpOnly, Secure, SameSite=Lax; CSRF protection built into Auth.js.
- Every query filters by the session's `user_id` (never trust a user id from the request body).
- Rate limit write endpoints per user.
- Account deletion endpoint that deletes progress, conversations, interviews and usage (GDPR/DPDP-style).
- Data export endpoint (JSON).

## Steps
1. Install and configure Auth.js with GitHub and Google OAuth apps (dev and prod callback URLs).
2. Drizzle adapter tables; session strategy (database sessions or JWT, choose and justify).
3. Progress APIs with zod validation and optimistic updates in the UI.
4. LocalStorage → account merge on first login.
5. Dashboard page: per-track progress bars, streaks (Observer from Phase 2), "continue where you left off".
6. Export and delete-account flows with confirmation.

## Checklist
- [ ] GitHub and Google sign-in working locally
- [ ] Protected API routes and per-user query scoping
- [ ] Topic completion and milestone APIs with optimistic UI
- [ ] LocalStorage progress merged into the account on first sign-in
- [ ] Dashboard reading from the database
- [ ] Data export and account deletion implemented and tested
- [ ] Playwright test: sign in (mock provider), complete a topic, reload on another browser context, still completed

## Done when
Progress syncs across devices, users can export or delete everything, and no endpoint can read another user's data.

Related: [OAuth 2.0](/hld/33-oauth2/) · [JWT vs sessions](/hld/34-jwt-vs-session/) · [Web attacks](/hld/35-web-attacks-csrf-xss-cors-sqli/) · [Privacy](/ai/26-privacy-pii/)
