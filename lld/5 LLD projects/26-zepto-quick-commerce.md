---
title: Build Zepto — 10-Minute Quick Commerce
group: Projects
tone: project
level: Advanced
tagline: Dark stores, inventory, nearest-store selection and order splitting across stores.
source: Coder Army · Lecture 26
---
## Requirements
- Many **dark stores** (small warehouses) across the city, each with its own inventory.
- A user orders several products; the system finds the **nearest stores within range** that have stock.
- If one store can't fulfil everything, **split** the order across stores.
- Assign a **delivery partner** per store shipment.
- Inventory updates must be correct (no overselling).

## Design
```text
 ZeptoApp (facade)
   ├── DarkStoreManager «singleton» ◆──▶ * DarkStore (x, y)
   │                                        ├── InventoryManager ──▶ <<interface>> InventoryStore ◁── DbInventoryStore
   │                                        └── <<interface>> ReplenishStrategy ◁── ThresholdReplenish, WeeklyReplenish
   ├── OrderManager «singleton» ── placeOrder(user, items)
   │        1. nearbyStores(user, 5 km) sorted by distance
   │        2. greedy: take what each store has, move on until filled
   │        3. one DeliveryPartner per store shipment
   └── ProductFactory ── create(sku) → Product
```

## Patterns and why
| Pattern | Use |
|---|---|
| **Singleton** | store manager, order manager |
| **Strategy** | replenishment policy per store (threshold vs scheduled) |
| **Factory** | create products by SKU |
| **Facade** | `ZeptoApp` hides search + split + assign |
| **DIP** | `InventoryManager` depends on an `InventoryStore` interface (DB, Redis…) |

## The order-split algorithm
1. Filter stores within radius, sort by distance (closest first).
2. Check if **one** store has everything → single shipment (best).
3. Otherwise greedily allocate per item from the nearest store with stock.
4. If still unfilled → partial order / reject.

## HLD notes
Real systems keep stock in a fast store (Redis) with **atomic decrements** to prevent overselling, use **geo-indexes** (geohash / H3) for nearby search, and reserve stock with a TTL until payment succeeds.

## Interview questions
<details><summary>How do you choose stores for an order?</summary>

Filter by radius, sort by distance, prefer one store with everything, else split greedily.

</details>
<details><summary>How do you prevent overselling?</summary>

Atomic decrements (Redis/DB) and stock reservation with a TTL until payment succeeds.

</details>
<details><summary>Where is Strategy used?</summary>

Replenishment policies per store (threshold vs scheduled).

</details>

## Takeaway
LLD here is about clean ownership: stores own inventory, the order manager owns allocation, strategies own policy.
