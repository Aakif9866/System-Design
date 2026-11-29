---
title: Encryption — Symmetric, Asymmetric, Diffie-Hellman & Digital Signatures
group: Security
tone: hld
level: Intermediate
tagline: How AES, RSA, key exchange and signatures combine to make HTTPS work.
source: Shrayansh · Symmetric & Asymmetric Encryption
---
## Symmetric encryption — one shared key
The **same key** encrypts and decrypts.
- Algorithms: **AES** (128/256-bit, the standard), ChaCha20.
- ✅ Very fast — used for bulk data (files, disks, the body of HTTPS traffic).
- ❌ **Key distribution problem:** how do two strangers agree on a secret key over an insecure network?

## Asymmetric encryption — a key pair
- **Public key** (share with everyone) and **private key** (never leaves you).
- Encrypt with the **public** key → only the **private** key can decrypt (confidentiality).
- Sign with the **private** key → anyone with the **public** key can verify (authenticity).
- Algorithms: **RSA**, **ECC** (elliptic curves — smaller keys, same strength).
- ❌ ~1000× slower than AES → used only for small things: exchanging keys, signatures.

## Diffie–Hellman key exchange
Two parties create a **shared secret over a public channel** without ever sending it.
```text
 Public: prime p, generator g
 Alice picks secret a, sends A = gᵃ mod p
 Bob   picks secret b, sends B = gᵇ mod p
 Alice computes Bᵃ = gᵃᵇ mod p      Bob computes Aᵇ = gᵃᵇ mod p   → same secret!
 An eavesdropper sees g, p, A, B but can't feasibly compute gᵃᵇ (discrete log problem)
```
With fresh keys per session (**ECDHE**), you get **forward secrecy**: stealing the server's private key later can't decrypt past sessions.

## Hashing ≠ encryption
**Hash** (SHA-256) is one-way: fixed-size fingerprint, can't be reversed. Used for integrity and passwords (with **salt** and slow algorithms: bcrypt, scrypt, Argon2 — never plain SHA for passwords). **MAC/HMAC** = hash + secret key → integrity + authenticity with a shared key.

## Digital signatures
```text
 Sender: signature = Sign(privateKey, hash(message))
 Receiver: Verify(publicKey, hash(message), signature) → true/false
```
Proves **who** sent it (authenticity), that it wasn't **changed** (integrity), and the sender can't deny it (**non-repudiation**). Used in JWTs (RS256), software updates, certificates, UPI/payments.

## Certificates & HTTPS (TLS 1.3) — everything together
1. Client says hello; server sends its **certificate** (its public key signed by a trusted **Certificate Authority**).
2. Client verifies the CA signature → the server is really `bank.com`.
3. Both do **ECDHE** key exchange → shared session secret.
4. All traffic is encrypted with fast **symmetric AES-GCM** using that secret.

## Interview questions
<details><summary>Why does HTTPS use both asymmetric and symmetric crypto?</summary>

Asymmetric establishes trust and a shared key; symmetric (AES) is far faster for encrypting the actual traffic.

</details>
<details><summary>What is forward secrecy?</summary>

Ephemeral key exchange (ECDHE) means a stolen server key can't decrypt past sessions.

</details>
<details><summary>Hashing vs encryption?</summary>

Hashing is one-way (integrity, passwords with salt and slow algorithms); encryption is reversible with a key.

</details>

## Takeaway
Asymmetric crypto solves *trust and key exchange*; symmetric crypto does the *heavy lifting*; signatures prove *who said what*.
