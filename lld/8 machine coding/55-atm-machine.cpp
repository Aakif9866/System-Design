#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class Bank {                                       // stand-in for the real bank service
    map<string, pair<string, int>> accounts{{"CARD-1", {"1234", 10000}}};
public:
    bool verify(const string& card, const string& pin) { return accounts.at(card).first == pin; }
    int balance(const string& card) { return accounts.at(card).second; }
    bool debit(const string& card, int amt) { auto& a = accounts.at(card); if (a.second < amt) return false; a.second -= amt; return true; }
};

class Dispenser {                                  // greedy plan over note slots (chain of 2000 -> 500 -> 100)
    vector<pair<int, int>> slots{{2000, 2}, {500, 4}, {100, 10}};
public:
    bool plan(int amount, vector<pair<int, int>>& out) const {
        out.clear();
        for (auto [note, count] : slots) { int use = min(amount / note, count); if (use) out.push_back({note, use}); amount -= use * note; }
        return amount == 0;
    }
    void dispense(const vector<pair<int, int>>& p) {
        for (auto [note, n] : p) for (auto& s : slots) if (s.first == note) { s.second -= n; cout << "    " << n << " x Rs " << note << "\n"; }
    }
};

class ATM;
class State {
public:
    virtual void insertCard(ATM&, const string&) { cout << "    not allowed now\n"; }
    virtual void enterPin(ATM&, const string&) { cout << "    not allowed now\n"; }
    virtual void withdraw(ATM&, int) { cout << "    please insert card and enter PIN first\n"; }
    virtual void eject(ATM&) { cout << "    no card\n"; }
    virtual ~State() = default;
};

class ATM {
public:
    unique_ptr<State> state;
    Bank& bank; Dispenser dispenser;
    string card; int attempts = 0;
    explicit ATM(Bank& b);
    void set(unique_ptr<State> s) { state = std::move(s); }
    void insertCard(const string& c) { cout << "insert " << c << "\n"; state->insertCard(*this, c); }
    void enterPin(const string& p) { cout << "PIN ****\n"; state->enterPin(*this, p); }
    void withdraw(int a) { cout << "withdraw " << a << "\n"; state->withdraw(*this, a); }
    void eject() { cout << "eject\n"; state->eject(*this); }
};

class Idle : public State { public: void insertCard(ATM& atm, const string& c) override; };
class HasCard : public State {
public:
    void enterPin(ATM& atm, const string& pin) override;
    void eject(ATM& atm) override { atm.card.clear(); atm.set(make_unique<Idle>()); cout << "    card returned\n"; }
};
class Authenticated : public State {
public:
    void withdraw(ATM& atm, int amt) override {
        vector<pair<int, int>> notes;
        if (!atm.dispenser.plan(amt, notes)) { cout << "    ATM can't make this amount\n"; return; }   // plan first
        if (!atm.bank.debit(atm.card, amt)) { cout << "    insufficient funds\n"; return; }             // then debit
        atm.dispenser.dispense(notes);                                                                  // then dispense
        cout << "    balance now Rs " << atm.bank.balance(atm.card) << "\n";
    }
    void eject(ATM& atm) override { atm.card.clear(); atm.set(make_unique<Idle>()); cout << "    card returned, goodbye\n"; }
};

void Idle::insertCard(ATM& atm, const string& c) { atm.card = c; atm.attempts = 0; atm.set(make_unique<HasCard>()); cout << "    enter PIN\n"; }
void HasCard::enterPin(ATM& atm, const string& pin) {
    if (atm.bank.verify(atm.card, pin)) { atm.set(make_unique<Authenticated>()); cout << "    PIN ok\n"; return; }
    if (++atm.attempts == 3) { cout << "    3 wrong PINs: card retained\n"; atm.card.clear(); atm.set(make_unique<Idle>()); return; }
    cout << "    wrong PIN, " << 3 - atm.attempts << " attempts left\n";
}
ATM::ATM(Bank& b) : state(make_unique<Idle>()), bank(b) {}

int main() {
    Bank bank;
    ATM atm(bank);
    atm.withdraw(500);          // rejected: no card
    atm.insertCard("CARD-1");
    atm.enterPin("0000");
    atm.enterPin("1234");
    atm.withdraw(3800);
    atm.withdraw(150);          // can't make Rs 150 with these notes
    atm.withdraw(20000);        // ATM itself doesn't hold enough
    atm.eject();
}
