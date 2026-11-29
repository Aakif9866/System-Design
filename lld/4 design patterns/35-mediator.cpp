#include <algorithm>
#include <iostream>
#include <set>
#include <string>
#include <vector>
using namespace std;

class User;

class ChatMediator {
public:
    virtual void join(User* u) = 0;
    virtual void send(const string& msg, User* from) = 0;
    virtual void sendPrivate(const string& msg, User* from, const string& to) = 0;
    virtual ~ChatMediator() = default;
};

class User {                       // colleague: knows only the mediator
    string name;
    ChatMediator& room;
public:
    User(string n, ChatMediator& r) : name(std::move(n)), room(r) { room.join(this); }
    const string& getName() const { return name; }
    void send(const string& msg) { room.send(msg, this); }
    void whisper(const string& to, const string& msg) { room.sendPrivate(msg, this, to); }
    void receive(const string& msg, const string& from) { cout << "  [" << name << "] " << from << ": " << msg << "\n"; }
};

class ChatRoom : public ChatMediator {
    vector<User*> users;
    set<pair<string, string>> mutes;   // (who muted, whom)
public:
    void join(User* u) override { users.push_back(u); }
    void mute(const string& who, const string& whom) { mutes.insert({who, whom}); }

    void send(const string& msg, User* from) override {
        cout << from->getName() << " -> all\n";
        for (auto* u : users)
            if (u != from && !mutes.count({u->getName(), from->getName()}))
                u->receive(msg, from->getName());
    }
    void sendPrivate(const string& msg, User* from, const string& to) override {
        cout << from->getName() << " -> " << to << " (private)\n";
        auto it = find_if(users.begin(), users.end(), [&](User* u) { return u->getName() == to; });
        if (it != users.end()) (*it)->receive(msg, from->getName());
    }
};

int main() {
    ChatRoom room;
    User amit("Amit", room), neha("Neha", room), ravi("Ravi", room);

    amit.send("Hi everyone!");
    room.mute("Ravi", "Amit");          // Ravi mutes Amit
    amit.send("Did you watch the match?");
    neha.whisper("Ravi", "Amit talks too much :)");
}
