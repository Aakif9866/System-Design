---
title: Stack Overflow — Q&A Platform
group: Machine Coding
tone: project
level: Advanced
tagline: Questions, answers, comments, votes, reputation, tags and search, with rules enforced in one place.
---
## Requirements
- Users post **questions** (with tags), **answers** and **comments**.
- Upvote/downvote questions and answers; one vote per user per post; you can't vote on your own post.
- **Reputation**: +10 for an upvote on your answer, +5 on your question, −2 for a downvote; +15 when your answer is accepted.
- The question author can **accept** one answer. Search by tag or keyword.

## Design
```text
 StackOverflow «facade»
   ├── users, questions, answers, tagIndex: map<tag, set<questionId>>
   ├── <<abstract>> Post(id, author, body, votes map<user, ±1>)  vote(user, ±1)
   │        ▲             ▲
   │    Question(title, tags, answers, accepted)   Answer(questionId)
   ├── Comment(author, text) attached to any Post
   └── ReputationPolicy ◁── DefaultReputation          ← Strategy (points per event)
 Events (Upvoted, Accepted…) → ReputationPolicy updates User.reputation   ← Observer-style
```

## Rules belong to the domain
Voting rules (one vote per user, no self-votes, switching from down to up) live in `Post::vote`, not in controllers. That's encapsulation: the object protects its own invariants.

## Interview questions
<details><summary>How do you allow changing a vote?</summary>

Store votes as `map<userId, ±1>`; a new vote replaces the old and the score delta is new − old.

</details>
<details><summary>How would search work at scale?</summary>

An inverted index (Elasticsearch) over titles, bodies and tags, ranked by text relevance plus votes and recency.

</details>
<details><summary>Why make reputation a separate policy?</summary>

Point values change often; isolating them keeps Post and Question stable (OCP).

</details>

## Takeaway
Posts guard their own voting rules, a policy maps events to reputation, and a tag index powers browsing.
