// Simulates 2PC and an orchestrated Saga for "place order".
#include <functional>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ---------------- Two-Phase Commit ----------------
struct Participant {
    string name; bool canCommit;
    bool prepare() { cout << "  " << name << ": PREPARE -> " << (canCommit ? "YES (locked)" : "NO") << "\n"; return canCommit; }
    void commit()   { cout << "  " << name << ": COMMIT\n"; }
    void rollback() { cout << "  " << name << ": ROLLBACK\n"; }
};

void twoPhaseCommit(vector<Participant> ps) {
    bool allYes = true;
    for (auto& p : ps) allYes = p.prepare() && allYes;          // phase 1 (ask everyone)
    for (auto& p : ps) allYes ? p.commit() : p.rollback();      // phase 2
    cout << "  => " << (allYes ? "GLOBAL COMMIT" : "GLOBAL ABORT") << "\n";
}

// ---------------- Saga (orchestration) ----------------
struct Step { string name; function<bool()> action; function<void()> compensate; };

void runSaga(const vector<Step>& steps) {
    vector<const Step*> done;
    for (auto& s : steps) {
        if (s.action()) { done.push_back(&s); continue; }
        cout << "  step '" << s.name << "' failed -> compensating in reverse\n";
        for (auto it = done.rbegin(); it != done.rend(); ++it) (*it)->compensate();
        cout << "  => SAGA ROLLED BACK (eventually consistent)\n";
        return;
    }
    cout << "  => SAGA COMPLETED\n";
}

int main() {
    cout << "2PC, all healthy:\n";
    twoPhaseCommit({{"OrderDB", true}, {"PaymentDB", true}, {"InventoryDB", true}});
    cout << "2PC, inventory out of stock:\n";
    twoPhaseCommit({{"OrderDB", true}, {"PaymentDB", true}, {"InventoryDB", false}});

    bool inStock = false;
    cout << "Saga, inventory out of stock:\n";
    runSaga({
        {"create order",   [] { cout << "  order #77 created (PENDING)\n"; return true; },  [] { cout << "  order #77 CANCELLED\n"; }},
        {"charge payment", [] { cout << "  Rs 499 charged\n"; return true; },               [] { cout << "  Rs 499 REFUNDED\n"; }},
        {"reserve stock",  [&] { cout << "  reserving stock...\n"; return inStock; },       [] { cout << "  stock released\n"; }},
        {"confirm order",  [] { cout << "  order #77 CONFIRMED\n"; return true; },          [] {}},
    });
}
