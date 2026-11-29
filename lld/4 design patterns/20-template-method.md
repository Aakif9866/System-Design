---
title: Template Method Pattern
group: Behavioral Patterns
tone: behavioral
level: Intermediate
tagline: Fix the steps of an algorithm in a base class; let subclasses fill in the steps that vary.
source: Coder Army · Lecture 20
---
## The idea in one line
**The base class owns the recipe (the order of steps); subclasses customise individual steps.**

> Making tea or coffee: boil water → brew → pour into cup → add condiments. The *order* is fixed. Only "brew" and "condiments" differ.

## Structure
```text
 <<abstract>> ModelTrainer
   + train()  ← the template method (non-virtual, final order)
       loadData();  preprocess();  trainModel();  evaluate();  save();
   # loadData()   (common, implemented here)
   # preprocess() (hook: default does nothing, can override)
   # trainModel() = 0   (must override)
   # evaluate()   = 0   (must override)
        ▲                       ▲
 NeuralNetworkTrainer     DecisionTreeTrainer
```
- **Template method** — public, non-virtual, defines the skeleton. Subclasses can't reorder steps.
- **Abstract steps** — pure virtual, every subclass must provide them.
- **Hooks** — virtual with a default; subclasses *may* override.

## Hollywood Principle
> "Don't call us, we'll call you."

The base class calls the subclass's methods — not the other way round. High-level flow stays in one place.

## Template Method vs Strategy
| Template Method | Strategy |
|---|---|
| inheritance | composition |
| varies *steps* of one algorithm | swaps the *whole* algorithm |
| decided at compile time | can change at run time |

## When to use
Frameworks and pipelines: data-processing pipelines, ML training, game loops, report generation (header → body → footer), payment flows (validate → debit → notify).

## Interview questions
<details><summary>What is the Hollywood Principle?</summary>

"Don't call us, we'll call you": the base class controls the flow and calls subclass hooks.

</details>
<details><summary>Hooks vs abstract steps?</summary>

Abstract steps must be overridden; hooks have a default and may be overridden.

</details>
<details><summary>Why make the template method non-virtual?</summary>

So subclasses can't change the order of steps, only the steps themselves.

</details>

## Takeaway
Put the invariant workflow in one place and let subclasses fill blanks — no duplicated orchestration.
