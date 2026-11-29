---
title: Build a Discount Coupon Engine
group: Projects
tone: project
level: Advanced
tagline: Stackable coupons and bank offers applied in order through a chain, with strategies computing the discount.
source: Coder Army · Lecture 24
---
## Requirements
- A cart has items with categories; customers may have bank cards.
- Coupons: **seasonal** (10% off clothing), **loyalty** (₹ off above a threshold), **bank offer** (HDFC card: 15% up to ₹500), **bulk** (₹100 off above ₹1000)…
- Coupons are checked **in priority order**; some are **combinable**, some stop the chain.
- Easy to add a new coupon type.

## Design
```text
 CouponManager «singleton»
   + register(coupon)        builds the chain in priority order
   + applyAll(cart)          head.apply(cart)

 <<abstract>> Coupon  (Chain of Responsibility)
   - next: Coupon*
   + apply(cart): if (isApplicable(cart)) { d = getDiscount(cart); cart.applyDiscount(d);
                                             if (!isCombinable()) return; }
                  next->apply(cart)
   # isApplicable(cart) = 0, getDiscount(cart) = 0, isCombinable()
       ▲             ▲                ▲               ▲
  SeasonalOffer  LoyaltyDiscount  BulkPurchase    BankingCoupon

 DiscountStrategy (Strategy) ◁── FlatDiscount, PercentDiscount, PercentWithCap
 DiscountStrategyManager «singleton» : get(type, params)                     ← Factory-ish
```

## Patterns and why
| Pattern | Use |
|---|---|
| **Chain of Responsibility** | coupons evaluated in order; non-combinable ones stop the chain |
| **Strategy** | *how* the discount is computed (flat, %, % with cap) is separate from *when* it applies |
| **Singleton** | one coupon manager and strategy manager |

## Ordering & rules to discuss in interviews
- Apply percentage coupons **before** flat ones? (order changes the final price — make it explicit).
- Never let the total go below zero.
- Concurrency: coupon usage limits ("first 100 users") need atomic counters / DB locks in HLD.

## Interview questions
<details><summary>Why separate eligibility and calculation?</summary>

The chain decides *if* a coupon applies; the strategy decides *how much*. Each can change independently.

</details>
<details><summary>How do non-combinable coupons work?</summary>

They stop the chain after applying.

</details>
<details><summary>What must you guard against?</summary>

Total going below zero and ordering ambiguity (percent before flat or after).

</details>

## Takeaway
Separate *eligibility* (the chain) from *calculation* (the strategy) and new offers become one small class each.
