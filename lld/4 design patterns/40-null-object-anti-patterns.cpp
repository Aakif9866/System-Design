#include <iostream>
#include <memory>
#include <string>
using namespace std;

class Logger {
public:
    virtual void info(const string& msg) = 0;
    virtual ~Logger() = default;
};
class ConsoleLogger : public Logger {
public:
    void info(const string& msg) override { cout << "[INFO] " << msg << "\n"; }
};
class NullLogger : public Logger {          // the Null Object: valid, does nothing
public:
    void info(const string&) override {}
};

class User {
public:
    virtual string name() const = 0;
    virtual double discount() const = 0;
    virtual ~User() = default;
};
class PremiumUser : public User {
    string n;
public:
    explicit PremiumUser(string s) : n(std::move(s)) {}
    string name() const override { return n; }
    double discount() const override { return 0.2; }
};
class GuestUser : public User {             // Null Object for "not logged in"
public:
    string name() const override { return "Guest"; }
    double discount() const override { return 0.0; }
};

unique_ptr<User> findUser(const string& sessionId) {
    if (sessionId == "abc123") return make_unique<PremiumUser>("Riya");
    return make_unique<GuestUser>();        // never nullptr
}

void checkout(const string& session, double amount, Logger& log) {
    auto user = findUser(session);          // no null checks anywhere below
    double payable = amount * (1 - user->discount());
    log.info("checkout by " + user->name());
    cout << user->name() << " pays Rs " << payable << "\n";
}

int main() {
    ConsoleLogger console;
    NullLogger silent;
    checkout("abc123", 1000, console);
    checkout("unknown", 1000, console);
    checkout("abc123", 500, silent);        // logging disabled without if-checks
}
