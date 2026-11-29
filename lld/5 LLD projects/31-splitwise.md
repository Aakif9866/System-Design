---
title: Build Splitwise — Expense Sharing
group: Projects
tone: project
level: Advanced
tagline: Groups, expenses split equally / exactly / by percentage, balances, and minimum-transactions settlement.
source: Coder Army · Lecture 31
---
## Requirements
- Users and groups; add an expense paid by one user, split among several.
- Split types: **equal**, **exact amounts**, **percentage**.
- Show who owes whom; **simplify debts** to the minimum number of transactions.
- Notify group members when an expense is added.

## Design
```text
 Splitwise «singleton, facade»
   ├── users, groups
   ├── <<interface>> SplitStrategy  + calculate(amount, users, values): vector<Split>   ← Strategy
   │       ▲             ▲               ▲
   │   EqualSplit    ExactSplit     PercentageSplit
   ├── SplitFactory.get(type)                                                         ← Factory
   └── DebtSimplifier  (net balance + greedy matching)

 Group ◆──▶ * User, * Expense, BalanceSheet (map<user, map<user, double>>)
 Expense: paidBy, amount, vector<Split{user, amount}>
 Group notifies members (Observer)
```

## Validations (interviewers check these)
- Exact splits must sum to the total; percentages must sum to 100.
- Rounding: ₹100 / 3 = 33.33 × 3 = 99.99 → give the remainder paisa to one person. Work in **paise (integers)**, never floats, for money.

## Debt simplification
1. Compute each person's **net balance** (paid − owed).
2. Put creditors (+) and debtors (−) in two lists/heaps.
3. Repeatedly settle the largest debtor against the largest creditor with `min(|debt|, credit)`.

This gives at most *n − 1* transactions. (Finding the true minimum is NP-hard; greedy is the standard answer.)

```text
 A paid 900 for A,B,C   → B owes A 300, C owes A 300
 B paid 300 for B,C     → C owes B 150
 net: A +600, B −150, C −450  →  C pays A 450, B pays A 150   (2 transactions)
```

## Interview questions
<details><summary>Why store money as integers?</summary>

Floats can't represent paise exactly; rounding errors accumulate. Use integer paise.

</details>
<details><summary>How do you simplify debts?</summary>

Compute net balances, then repeatedly settle the largest debtor with the largest creditor (greedy, at most n−1 transfers).

</details>
<details><summary>How do you validate a percentage split?</summary>

Percentages must sum to 100; give any rounding remainder to one person.

</details>

## Takeaway
Strategy for split rules, integer money, and a net-balance greedy for settlement — that's Splitwise.
