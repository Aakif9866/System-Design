---
title: "Lab: Eval Harness with LLM Judges"
group: Hands-on Labs
tone: project
level: Intermediate
difficulty: Intermediate
stack: Python (uv) or TypeScript · Anthropic SDK
kind: project
tagline: A repeatable eval runner: datasets, code graders, calibrated LLM judges, dev/test splits and CI regression gates.
---
## What you'll build
A small framework that runs your RAG tutor (lab 41) or support agent against a dataset, grades each output with code checks and an LLM judge, reports per-category scores, and fails CI on regressions.

## What you'll learn
[Evals](/ai/23-evals/) · [Retrieval evaluation](/ai/10-retrieval-evaluation/) · [MLOps](/ai/33-mlops/) · [Observability](/ai/25-llm-observability/)

## Architecture
```text
 dataset.jsonl {id, input, expected_facts[], category, split}
 runner → system under test (concurrency-limited) → outputs.jsonl
 graders: code (schema, citations present, forbidden phrases) + LLM judge (rubric: faithfulness, completeness 1–5)
 report: scores by category & split, diffs vs last baseline, worst cases → markdown/HTML
 CI: run dev split on PRs touching prompts; fail if score drops > 2 points
```

## Stack & libraries
| Concern | Library |
|---|---|
| Runner | Python with `uv` (`asyncio`) or TypeScript (`p-limit`) |
| LLM + judge | `anthropic` / `@anthropic-ai/sdk` (judge on a fixed model and prompt version, e.g. `claude-haiku-5-5` once calibrated) |
| Data | JSONL files in the repo |
| Reports | `jinja2` / simple HTML |
| Off-the-shelf options | promptfoo, deepeval, Braintrust, Langfuse datasets |

## Milestones
- [ ] 60-case dataset from real questions, tagged by category, split 40 dev / 20 test
- [ ] Runner with concurrency limits, retries and cached outputs per run id
- [ ] Code graders (schema validity, citation format, length bounds)
- [ ] LLM judge with an explicit rubric that reasons before scoring
- [ ] Label 30 outputs yourself; measure judge–human agreement; refine the rubric
- [ ] Per-category report and comparison with the previous baseline
- [ ] GitHub Actions job that runs the dev split and fails on regression
- [ ] Track cost per eval run

## Done when
Your judge agrees with you on ≥ 85% of labelled cases and a prompt regression is caught automatically in CI.

## Stretch goals
Pairwise comparisons between prompt versions · online eval sampling from production traces.
