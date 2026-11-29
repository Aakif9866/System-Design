#include <iostream>
#include <memory>
#include <string>
using namespace std;

class VendingMachine;

class State {
public:
    virtual void insertCoin(VendingMachine& m, int amount) = 0;
    virtual void selectItem(VendingMachine& m) = 0;
    virtual void refund(VendingMachine& m) = 0;
    virtual string name() const = 0;
    virtual ~State() = default;
};

class VendingMachine {
    unique_ptr<State> state;
public:
    int stock, price = 20, balance = 0;
    explicit VendingMachine(int s);
    void setState(unique_ptr<State> s) { state = std::move(s); cout << "    -> state: " << state->name() << "\n"; }
    void insertCoin(int a) { cout << "insertCoin(" << a << ")\n"; state->insertCoin(*this, a); }
    void selectItem()      { cout << "selectItem()\n"; state->selectItem(*this); }
    void refund()          { cout << "refund()\n"; state->refund(*this); }
};

class IdleState;  // forward declarations so states can reference each other
class HasCoinState;
class SoldOutState;

class SoldOutState : public State {
public:
    void insertCoin(VendingMachine&, int a) override { cout << "    sold out, returning Rs " << a << "\n"; }
    void selectItem(VendingMachine&) override { cout << "    sold out\n"; }
    void refund(VendingMachine&) override { cout << "    nothing to refund\n"; }
    string name() const override { return "SoldOut"; }
};

class HasCoinState : public State {
public:
    void insertCoin(VendingMachine& m, int a) override { m.balance += a; cout << "    balance Rs " << m.balance << "\n"; }
    void selectItem(VendingMachine& m) override;
    void refund(VendingMachine& m) override;
    string name() const override { return "HasCoin"; }
};

class IdleState : public State {
public:
    void insertCoin(VendingMachine& m, int a) override {
        m.balance += a;
        cout << "    balance Rs " << m.balance << "\n";
        m.setState(make_unique<HasCoinState>());
    }
    void selectItem(VendingMachine&) override { cout << "    insert a coin first\n"; }
    void refund(VendingMachine&) override { cout << "    nothing to refund\n"; }
    string name() const override { return "Idle"; }
};

void HasCoinState::selectItem(VendingMachine& m) {
    if (m.balance < m.price) { cout << "    need Rs " << m.price - m.balance << " more\n"; return; }
    m.balance -= m.price;
    m.stock--;
    cout << "    dispensing item! change Rs " << m.balance << "\n";
    m.balance = 0;
    if (m.stock == 0) m.setState(make_unique<SoldOutState>());
    else m.setState(make_unique<IdleState>());
}
void HasCoinState::refund(VendingMachine& m) {
    cout << "    refunded Rs " << m.balance << "\n";
    m.balance = 0;
    m.setState(make_unique<IdleState>());
}

VendingMachine::VendingMachine(int s) : stock(s) {
    state = s > 0 ? unique_ptr<State>(make_unique<IdleState>()) : make_unique<SoldOutState>();
}

int main() {
    VendingMachine vm(2);
    vm.selectItem();      // idle: rejected
    vm.insertCoin(10);
    vm.selectItem();      // not enough
    vm.insertCoin(20);
    vm.selectItem();      // dispense, change 10
    vm.insertCoin(20);
    vm.refund();
    vm.insertCoin(50);
    vm.selectItem();      // last item -> SoldOut
    vm.insertCoin(20);
}
