#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>
using namespace std;

struct User { string name; int reputation = 1; };

class ReputationPolicy {
public:
    int vote(bool isAnswer, int delta) const { return delta > 0 ? (isAnswer ? 10 : 5) * delta : 2 * delta; }
    int accepted() const { return 15; }
};

class Post {
    map<User*, int> votes;                     // one vote per user
public:
    int id; User* author; string body; bool isAnswer;
    Post(int i, User* a, string b, bool ans) : id(i), author(a), body(std::move(b)), isAnswer(ans) {}
    virtual ~Post() = default;
    int score() const { int s = 0; for (auto& [u, v] : votes) s += v; return s; }
    int vote(User* voter, int value) {         // returns the score delta (domain rules live here)
        if (voter == author) { cout << "  " << voter->name << " can't vote on own post\n"; return 0; }
        int old = votes.count(voter) ? votes[voter] : 0;
        votes[voter] = value;
        return value - old;
    }
};
class Answer : public Post { public: Answer(int i, User* a, string b) : Post(i, a, std::move(b), true) {} };
class Question : public Post {
public:
    string title; set<string> tags; vector<Answer*> answers; Answer* accepted = nullptr;
    Question(int i, User* a, string t, string b, set<string> tg) : Post(i, a, std::move(b), false), title(std::move(t)), tags(std::move(tg)) {}
};

class StackOverflow {
    vector<unique_ptr<Post>> posts;
    map<string, set<Question*>> tagIndex;
    ReputationPolicy rep;
    int nextId = 1;
public:
    Question* ask(User* u, const string& title, const string& body, set<string> tags) {
        auto q = make_unique<Question>(nextId++, u, title, body, tags);
        Question* raw = q.get();
        for (auto& t : tags) tagIndex[t].insert(raw);
        posts.push_back(std::move(q));
        return raw;
    }
    Answer* answer(User* u, Question* q, const string& body) {
        auto a = make_unique<Answer>(nextId++, u, body);
        Answer* raw = a.get();
        q->answers.push_back(raw);
        posts.push_back(std::move(a));
        return raw;
    }
    void vote(User* voter, Post* p, int value) {
        int delta = p->vote(voter, value);
        if (delta) p->author->reputation += rep.vote(p->isAnswer, delta);
    }
    void accept(User* u, Question* q, Answer* a) {
        if (u != q->author) { cout << "  only the asker can accept\n"; return; }
        q->accepted = a; a->author->reputation += rep.accepted();
    }
    void byTag(const string& tag) {
        cout << "  [" << tag << "]:";
        for (auto* q : tagIndex[tag]) cout << " \"" << q->title << "\" (score " << q->score() << ", " << q->answers.size() << " answers)";
        cout << "\n";
    }
};

int main() {
    User riya{"riya"}, kabir{"kabir"}, meera{"meera"};
    StackOverflow so;
    auto q = so.ask(&riya, "Why use a virtual destructor?", "Deleting via base pointer leaks...", {"c++", "oop"});
    auto a = so.answer(&kabir, q, "Without it only the base destructor runs.");
    so.vote(&meera, q, +1);
    so.vote(&meera, a, +1);
    so.vote(&riya, a, +1);
    so.vote(&kabir, a, +1);          // self-vote rejected
    so.vote(&meera, a, -1);          // meera switches her vote: delta -2
    so.accept(&riya, q, a);
    so.byTag("c++");
    for (auto* u : {&riya, &kabir, &meera}) cout << "  " << u->name << " reputation " << u->reputation << "\n";
}
