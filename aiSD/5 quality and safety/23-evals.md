---
title: Evals — Testing LLM Systems
group: Quality & Safety
tone: hld
level: Intermediate
tagline: Unit tests for probabilistic systems: datasets, graders (code, LLM judges, humans), offline and online evaluation.
---
## Why evals
You can't unit-test "is this answer good?" with `assertEquals`. Prompts, models and retrieval all change behaviour statistically. An **eval** = a dataset of inputs + a way to grade outputs, run on every change.

## Building one
1. **Collect inputs**: real user queries (best), edge cases, known failures, adversarial cases.
2. **Define what good means** per case: exact answer, required facts, format, tone, safety.
3. **Choose graders**:
| Grader | Use for |
|---|---|
| Code checks | exact match, JSON schema, regex, contains citation, tool called correctly |
| **LLM-as-judge** | open-ended quality against a rubric ("is the answer faithful to the context?") |
| Human review | calibrating judges, high-stakes or subjective outputs |
4. **Split** into a development set (iterate on it) and a held-out test set (report on it) to avoid overfitting prompts.

## LLM-as-judge done right
Give a specific rubric (1–5 with definitions, or pass/fail criteria), ask for reasoning before the score, prefer pairwise comparisons for subtle differences, and **validate the judge against human labels** before trusting it.

## Offline vs online
| Offline (before release) | Online (in production) |
|---|---|
| fixed dataset, run in CI on prompt/model changes | user feedback (thumbs), A/B tests, sampled traces graded by judges |
| catches regressions | catches drift and real-world failures |

## Interview questions
<details><summary>How would you know if a prompt change made the bot better?</summary>

Run the eval set before and after, compare scores on a held-out split, and check regressions per category, not just the average.

</details>
<details><summary>How do you trust an LLM judge?</summary>

Give it a precise rubric and measure agreement with human labels on a sample; recalibrate or replace it if agreement is low.

</details>
<details><summary>Where do eval examples come from?</summary>

Production logs, support tickets, known failures, domain experts, and synthetic cases reviewed by humans.

</details>

## Takeaway
No eval, no engineering: build a dataset from real usage, grade with code + calibrated judges + humans, and run it on every change.
