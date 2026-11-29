---
title: Inheritance & Polymorphism
group: Foundations
tone: concept
level: Beginner
tagline: Reuse code through "is-a" relationships and let one call behave differently per object.
source: Coder Army · Lecture 3
---
## Inheritance — "is-a"
> A `ManualCar` **is a** `Car`. An `ElectricCar` **is a** `Car`. Common things (brand, start, stop) live in `Car` once.

- Child class gets the parent's members and adds or changes behaviour.
- Syntax: `class ElectricCar : public Car { ... };`
- Use `protected` for members children need but outsiders shouldn't touch.

**Rule of thumb:** inherit only for a true "is-a". If it's "has-a" (a car *has an* engine), use a member variable — that's **composition**, and it's usually preferred.

## Polymorphism — "many forms"
The same call does different things depending on the object.

### 1. Compile-time (static) polymorphism — method overloading
Same function name, different parameters. The compiler picks the right one.
```cpp
void accelerate();          // +10 km/h
void accelerate(int speed); // custom speed
```

### 2. Run-time (dynamic) polymorphism — method overriding
Parent declares a `virtual` function; each child overrides it. A `Car*` pointing to an `ElectricCar` calls the electric version **at run time**.

```text
          Car (virtual accelerate)
         /                     \
  ManualCar                ElectricCar
  accelerate(): "shift gear"  accelerate(): "silent boost"
```

## How `virtual` works (one level deeper)
Each class with virtual functions gets a **vtable** (table of function pointers). Each object has a hidden **vptr** to its class's vtable. Calling `car->accelerate()` follows vptr → vtable → correct function. That's why you need a pointer/reference: copying an `ElectricCar` into a plain `Car` value "slices" off the child part.

## Must-know C++ rules
- Make the base destructor `virtual`, or deleting a child through a base pointer leaks.
- Mark overrides with `override` — the compiler catches typos in the signature.
- A class with at least one `= 0` function is **abstract** and can't be instantiated.

## Interview questions
<details><summary>Overloading vs overriding?</summary>

Overloading = same name, different parameters, chosen at compile time. Overriding = child redefines a `virtual` function of the parent, chosen at run time through a pointer/reference.

</details>
<details><summary>Why must a base class have a virtual destructor?</summary>

Deleting a child through a base pointer without it calls only the base destructor, leaking the child's resources (undefined behaviour).

</details>
<details><summary>What is object slicing?</summary>

Copying a derived object into a base-class *value* cuts off the derived part, so virtual calls use the base version. Use pointers or references.

</details>
<details><summary>When should you prefer composition over inheritance?</summary>

When the relationship is has-a, or when behaviour must vary independently or change at run time. Inheritance couples child to parent tightly.

</details>

## Takeaway
Inheritance shares code; polymorphism lets you write code against the **parent** and have each **child** do the right thing — the foundation of nearly every design pattern.
