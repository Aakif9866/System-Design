#include <iostream>
#include <memory>
using namespace std;

class MoneyHandler {
protected:
    MoneyHandler* next = nullptr;
public:
    MoneyHandler* setNext(MoneyHandler* n) { next = n; return n; }  // returns n so we can chain calls
    virtual void dispense(int amount) = 0;
    virtual ~MoneyHandler() = default;
};

class NoteHandler : public MoneyHandler {
    int note; int available;
public:
    NoteHandler(int n, int count) : note(n), available(count) {}
    void dispense(int amount) override {
        int use = min(amount / note, available);
        if (use > 0) {
            available -= use;
            cout << "  " << use << " x Rs " << note << "\n";
        }
        int remaining = amount - use * note;
        if (remaining == 0) return;
        if (next) next->dispense(remaining);
        else cout << "  Cannot dispense remaining Rs " << remaining << "\n";  // ponytail: no rollback of notes already handed out; a real ATM checks the full plan first
    }
};

int main() {
    NoteHandler h2000(2000, 2), h500(500, 10), h100(100, 20);
    h2000.setNext(&h500)->setNext(&h100);   // build the chain

    for (int amt : {3800, 4900, 750}) {
        cout << "Withdraw Rs " << amt << ":\n";
        h2000.dispense(amt);
    }
}
