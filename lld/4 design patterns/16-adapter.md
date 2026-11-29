---
title: Adapter Pattern
group: Structural Patterns
tone: structural
level: Intermediate
tagline: Make an incompatible class fit the interface your code expects — like a travel plug adapter.
source: Coder Army · Lecture 16
---
## The idea in one line
**A wrapper that translates one interface into another, so two classes that couldn't talk now can.**

> Your Indian laptop charger won't fit a UK socket. You don't rewire the laptop or the wall — you use a plug adapter.

## The problem
Your app expects a `ReportGenerator` with `getJsonData()`. A third-party library gives you `XmlDataProvider::getXml()`. You can't change the library and don't want to change your app.

## The solution
```text
 Client ──▶ <<interface>> Target (getJsonData)
                   ▲
             XmlToJsonAdapter ◆──▶ Adaptee: XmlDataProvider (getXml)
             getJsonData() { xml = adaptee.getXml(); return convert(xml); }
```
- **Target** — what the client wants.
- **Adaptee** — the existing incompatible class.
- **Adapter** — implements Target, holds an Adaptee, translates calls.

### Object adapter vs Class adapter
- **Object adapter** (composition, shown above) — preferred, works with any subclass of the adaptee.
- **Class adapter** (multiple inheritance in C++: `class Adapter : public Target, private Adaptee`) — less flexible.

## When to use
- Integrating third-party libraries / legacy code (payment gateways, old SOAP APIs).
- Normalising many vendors behind one interface (Razorpay, Stripe, PayPal → `PaymentGateway`).

## Adapter vs Facade vs Decorator
| Pattern | Purpose |
|---|---|
| Adapter | changes an interface to match another |
| Facade | simplifies many interfaces into one |
| Decorator | keeps the interface, adds behaviour |

## Interview questions
<details><summary>Object adapter vs class adapter?</summary>

Object adapter holds the adaptee (composition) and works with its subclasses; class adapter inherits from it (multiple inheritance in C++) and is less flexible.

</details>
<details><summary>When would you use Adapter in a real system?</summary>

Wrapping a third-party payment SDK or legacy API behind your own interface so you can swap vendors.

</details>
<details><summary>Adapter vs Facade?</summary>

Adapter converts one interface to another; Facade simplifies many interfaces into one.

</details>

## Takeaway
Adapter is a translator. Your code stays clean and talks only to the interface it was designed for.
