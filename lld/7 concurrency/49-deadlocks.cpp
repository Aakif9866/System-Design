// Bank transfers that would deadlock with naive locking, made safe two different ways.
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>
using namespace std;

struct Account { int id; long balance; mutex m; };

// DEADLOCK-PRONE (not called): transfer(A,B) and transfer(B,A) can each hold one lock
void naiveTransfer(Account& from, Account& to, long amt) {
    lock_guard<mutex> a(from.m);
    lock_guard<mutex> b(to.m);
    from.balance -= amt; to.balance += amt;
}

// Fix 1: global lock ordering by account id
void orderedTransfer(Account& from, Account& to, long amt) {
    Account& first = from.id < to.id ? from : to;
    Account& second = from.id < to.id ? to : from;
    lock_guard<mutex> a(first.m);
    lock_guard<mutex> b(second.m);
    from.balance -= amt; to.balance += amt;
}

// Fix 2: std::scoped_lock locks both with a deadlock-avoidance algorithm
void scopedTransfer(Account& from, Account& to, long amt) {
    scoped_lock lock(from.m, to.m);
    from.balance -= amt; to.balance += amt;
}

int main() {
    Account a{1, 10000, {}}, b{2, 10000, {}};
    vector<thread> ts;
    for (int i = 0; i < 4; i++) {
        ts.emplace_back([&] { for (int k = 0; k < 20000; k++) orderedTransfer(a, b, 1); });
        ts.emplace_back([&] { for (int k = 0; k < 20000; k++) scopedTransfer(b, a, 1); });   // opposite direction
    }
    for (auto& t : ts) t.join();
    cout << "A=" << a.balance << " B=" << b.balance << " total=" << a.balance + b.balance
         << " (money conserved, no deadlock across 160,000 opposite-direction transfers)\n";
    (void)naiveTransfer;
}
