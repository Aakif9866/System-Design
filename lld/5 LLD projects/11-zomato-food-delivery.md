---
title: Build Zomato — Food Delivery App
group: Projects
tone: project
level: Advanced
tagline: Restaurants, menus, carts, orders, payments and notifications — combining Strategy, Factory and Singleton.
source: Coder Army · Lecture 11
---
## Requirements
1. Users search restaurants by location and see menus.
2. Add items to a cart (from **one** restaurant at a time).
3. Place an order: **delivery** or **pickup**, **now** or **scheduled**.
4. Pay by UPI / card / wallet.
5. Get notified when the order is placed.

## Entities (nouns → classes)
`User`, `Restaurant`, `MenuItem`, `Cart`, `Order` (`DeliveryOrder`, `PickupOrder`), `PaymentStrategy`, `RestaurantManager`, `OrderManager`, `NotificationService`, `ZomatoApp` (facade).

## Class diagram
```text
 ZomatoApp (Facade) ──▶ RestaurantManager «singleton» ◆──▶ * Restaurant ◆──▶ * MenuItem
        │          ──▶ OrderManager «singleton» ◆──▶ * Order
        │
 User ◆──▶ Cart ──▶ Restaurant, * MenuItem

 <<abstract>> Order ──▶ PaymentStrategy        <<interface>> PaymentStrategy
   ▲          ▲                                  ▲          ▲          ▲
 Delivery   Pickup                            UPI        Card     Wallet

 <<interface>> OrderFactory ◁── NowOrderFactory, ScheduledOrderFactory
```

## Patterns used and why
| Pattern | Where | Why |
|---|---|---|
| **Strategy** | `PaymentStrategy` | new payment modes without touching `Order` |
| **Factory** | `NowOrderFactory` / `ScheduledOrderFactory` | creation rules (delivery vs pickup, timing) in one place |
| **Singleton** | `RestaurantManager`, `OrderManager` | one registry of restaurants/orders |
| **Facade** | `ZomatoApp` | client calls `checkout()` instead of 6 steps |
| **Inheritance** | `DeliveryOrder` / `PickupOrder` | shared order logic, different details |

## Place-order flow (sequence)
```text
 User → ZomatoApp.checkout(user, "delivery", upi)
          → OrderFactory.create(user, cart, type)  → Order
          → order.pay()  → PaymentStrategy.pay(total)
          → OrderManager.add(order)
          → NotificationService.notify(order)
          → cart.clear()
```

## Edge cases to mention
Cart from a different restaurant (clear or reject), item out of stock, payment failure (don't save the order), scheduled time in the past.

## Interview questions
<details><summary>Which patterns does the Zomato design use and why?</summary>

Strategy for payments, Factory for order creation, Singleton for managers, Facade for the app API.

</details>
<details><summary>How do you stop a cart mixing restaurants?</summary>

The cart stores its restaurant and rejects (or asks to clear on) items from another one.

</details>
<details><summary>What happens if payment fails?</summary>

The order is not saved and the cart is kept, so the user can retry.

</details>

## Takeaway
Real LLD projects are just patterns you already know, composed: Strategy for variation, Factory for creation, Singleton for registries, Facade for the API.
