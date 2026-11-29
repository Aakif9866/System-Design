#include <iostream>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>
using namespace std;

// ---------- Events: immutable facts ----------
struct AccountOpened { string owner; };
struct MoneyDeposited { int amount; };
struct MoneyWithdrawn { int amount; };
using Event = variant<AccountOpened, MoneyDeposited, MoneyWithdrawn>;

// ---------- Aggregate: state is derived from events ----------
class BankAccount {
    string owner; int balance = 0; int version = 0;
    vector<Event> pending;                             // new events not yet stored

    void apply(const Event& e) {
        if (auto* o = get_if<AccountOpened>(&e)) owner = o->owner;
        else if (auto* d = get_if<MoneyDeposited>(&e)) balance += d->amount;
        else if (auto* w = get_if<MoneyWithdrawn>(&e)) balance -= w->amount;
        version++;
    }
public:
    static BankAccount replay(const vector<Event>& history) {
        BankAccount a;
        for (auto& e : history) a.apply(e);
        return a;
    }
    // Commands validate, then record events
    void open(const string& who) { record(AccountOpened{who}); }
    void deposit(int amt) { if (amt <= 0) throw invalid_argument("bad amount"); record(MoneyDeposited{amt}); }
    void withdraw(int amt) { if (amt > balance) throw runtime_error("insufficient funds"); record(MoneyWithdrawn{amt}); }

    void record(const Event& e) { apply(e); pending.push_back(e); }
    vector<Event> takePending() { auto p = pending; pending.clear(); return p; }
    int getBalance() const { return balance; }
    int getVersion() const { return version; }
};

// ---------- Append-only event store ----------
class EventStore {
    vector<Event> stream;
public:
    void append(const vector<Event>& events) { stream.insert(stream.end(), events.begin(), events.end()); }
    vector<Event> load(size_t upTo = SIZE_MAX) const { return {stream.begin(), stream.begin() + min(upTo, stream.size())}; }
    size_t size() const { return stream.size(); }
};

string describe(const Event& e) {
    if (auto* o = get_if<AccountOpened>(&e)) return "AccountOpened(" + o->owner + ")";
    if (auto* d = get_if<MoneyDeposited>(&e)) return "MoneyDeposited(" + to_string(d->amount) + ")";
    return "MoneyWithdrawn(" + to_string(get<MoneyWithdrawn>(e).amount) + ")";
}

int main() {
    EventStore store;
    BankAccount acc;
    acc.open("Aditya"); acc.deposit(1000); acc.withdraw(300); acc.deposit(250);
    store.append(acc.takePending());

    try { acc.withdraw(5000); } catch (const exception& e) { cout << "Rejected command: " << e.what() << " (no event stored)\n"; }

    cout << "Event log:\n";
    for (auto& e : store.load()) cout << "  " << describe(e) << "\n";

    auto now = BankAccount::replay(store.load());
    cout << "Current balance (replayed " << now.getVersion() << " events): " << now.getBalance() << "\n";
    auto past = BankAccount::replay(store.load(2));
    cout << "Time travel - balance after event 2: " << past.getBalance() << "\n";
}
