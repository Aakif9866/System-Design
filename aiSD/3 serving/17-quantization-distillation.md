---
title: Quantisation, Distillation & Small Models
group: Serving
tone: structural
level: Advanced
tagline: Make models cheaper and faster: fewer bits per weight, smaller students trained by bigger teachers.
---
## Quantisation
Store weights (and sometimes activations/KV cache) in fewer bits.
| Format | Bytes/param | 70 B model | Quality |
|---|---|---|---|
| fp16/bf16 | 2 | 140 GB | baseline |
| int8 / fp8 | 1 | 70 GB | near-identical for most tasks |
| int4 (GPTQ, AWQ, GGUF Q4) | 0.5 | 35 GB | small drop, varies by task |

Benefits: fits on fewer/cheaper GPUs (or a laptop via llama.cpp/Ollama), faster decoding (less memory to read). Always **re-run your eval**: losses concentrate in reasoning, maths and long context.

## Distillation
Train a small **student** model to imitate a large **teacher** on your task, using the teacher's outputs (and sometimes its probabilities) as training data.
```text
 large model labels 50k real examples → fine-tune a small model on them → serve the small model at a fraction of the cost
```
Great for narrow, high-volume tasks (classification, extraction, routing). Check provider terms on using outputs for training.

## Choosing model size: a decision path
1. Prototype with the most capable model to learn what "good" looks like and build an eval.
2. Try lower effort / a cheaper tier of the same family on the eval.
3. For narrow high-volume tasks, consider a fine-tuned or distilled small model, possibly self-hosted and quantised.
4. Keep the big model for hard, rare or high-stakes requests (routing).

## Interview questions
<details><summary>What does int4 quantisation buy and cost?</summary>

About 4× less memory than fp16 and faster decoding, at a task-dependent quality loss you must measure.

</details>
<details><summary>When is distillation a good idea?</summary>

For a narrow, well-defined, high-volume task where a small student can match the teacher, cutting cost and latency dramatically.

</details>
<details><summary>Why start with the biggest model?</summary>

To establish the quality ceiling and an eval set; then you can measure exactly how much cheaper options lose.

</details>

## Takeaway
Quantise to fit and speed up, distil for narrow high-volume tasks, and let your eval decide how small you can go.
