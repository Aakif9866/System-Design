---
title: Tool Use (Function Calling)
group: Agents
tone: behavioral
level: Intermediate
tagline: Let the model call your APIs: tool schemas, the request–execute–respond loop, validation and safety.
---
## The idea in one line
**You describe functions (name, description, JSON schema); the model replies with a structured request to call one; your code runs it and sends the result back; the model continues.**

```text
 you → model: messages + tools [get_order_status(order_id), refund(order_id, amount)]
 model → you: tool_use { name: "get_order_status", input: { order_id: "A123" } }
 you: run the real function → { status: "delayed", eta: "2 days" }
 you → model: tool_result { ... }
 model → you: "Your order A123 is delayed; it should arrive in 2 days."
```
The model never executes anything itself; **your code is the gatekeeper**.

## Designing good tools
- **Few, well-named, well-described tools** beat many overlapping ones. The description is a prompt: say when to use it and when not.
- Tight schemas: enums, required fields, formats; enable **strict schema validation** so arguments always parse.
- Return concise, structured results (not 5,000-line JSON dumps); include error messages the model can act on.
- Make tools **idempotent** where possible; they may be retried.
- **Parallel calls**: the model may request several independent tools at once; run them concurrently and return all results together.

## Safety
- Validate arguments server-side as if they came from an untrusted user (they effectively do).
- **Authorise with the end user's permissions**, not a superuser key.
- Require **human confirmation** for irreversible actions (refunds, emails, deletes).
- Limit loop iterations, time and tokens.

## Interview questions
<details><summary>Who executes a tool call?</summary>

Your application. The model only proposes a call with arguments; your code validates, authorises, executes and returns the result.

</details>
<details><summary>How do you make tool arguments reliable?</summary>

Precise schemas with enums/required fields, strict validation mode, clear descriptions, and server-side validation with helpful error results.

</details>
<details><summary>How do you prevent a model from issuing a dangerous action?</summary>

Scope tools to the user's permissions, validate inputs, require human approval for irreversible actions, and log every call.

</details>

## Takeaway
Tools turn a text model into a system that acts. Keep tools few and precise, validate everything, run with user permissions, and gate irreversible actions.
