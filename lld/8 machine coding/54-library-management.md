---
title: Library Management System
group: Machine Coding
tone: project
level: Intermediate
tagline: Books vs copies, members, loans, reservations queue and fines, with clean separation of concerns.
---
## Requirements
- Catalogue of **books** (title, author, ISBN) with multiple physical **copies**.
- Members borrow copies (limit 3 per member, 14 days), return them, and pay **fines** for late returns.
- If all copies are out, a member can **reserve**; the next returned copy goes to the first in the queue (FIFO).
- Search by title or author.

## Design
```text
 Library «facade»
   ├── Catalog: map<isbn, Book>, search(title/author)
   ├── Book(isbn, title, author) ◆──▶ * BookCopy(barcode, status: AVAILABLE / LOANED / ON_HOLD)
   ├── LoanService: issue(member, isbn), returnCopy(barcode, day) → fine
   ├── ReservationQueue: map<isbn, queue<memberId>>
   ├── FinePolicy ◁── PerDayFine, CappedFine                         ← Strategy
   └── NotificationService (on hold available)                      ← Observer
 Member(id, name, activeLoans)   Loan(copy, member, issueDay, dueDay)
```
The key modelling insight: **Book ≠ BookCopy**. Availability belongs to copies; metadata belongs to books.

## Interview questions
<details><summary>Why separate Book and BookCopy?</summary>

Five copies share one title/author/ISBN; status, location and loan history belong to each physical copy.

</details>
<details><summary>What happens on return when someone has reserved the book?</summary>

The copy goes ON_HOLD for the first member in the reservation queue, who is notified; it isn't returned to general availability.

</details>
<details><summary>How do you make fines pluggable?</summary>

A `FinePolicy` strategy (per day, capped, free for students) injected into the loan service.

</details>

## Takeaway
Books describe, copies circulate, loans connect members to copies, and reservations are a FIFO queue per book.
