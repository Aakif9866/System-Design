#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

// ================= LSP: split by capability =================
class DepositOnlyAccount {
protected:
    double balance = 0;  // invariant: balance >= 0
public:
    virtual void deposit(double amt) { balance += amt; cout << "Deposited " << amt << ", balance " << balance << "\n"; }
    virtual ~DepositOnlyAccount() = default;
};
class WithdrawableAccount : public DepositOnlyAccount {
public:
    virtual void withdraw(double amt) = 0;
};
class SavingsAccount : public WithdrawableAccount {
public:
    void withdraw(double amt) override {
        if (amt > balance) { cout << "Insufficient funds\n"; return; }  // keeps the invariant
        balance -= amt;
        cout << "Savings withdraw " << amt << ", balance " << balance << "\n";
    }
};
class FixedDepositAccount : public DepositOnlyAccount {};  // no withdraw at all: can't be misused

void monthEndWithdraw(vector<WithdrawableAccount*>& accounts) {
    for (auto* a : accounts) a->withdraw(100);  // safe for EVERY child
}

// ================= ISP: small interfaces =================
class TwoDShape { public: virtual double area() const = 0; virtual ~TwoDShape() = default; };
class ThreeDShape { public: virtual double area() const = 0; virtual double volume() const = 0; virtual ~ThreeDShape() = default; };
class Square : public TwoDShape {
    double s;
public:
    explicit Square(double side) : s(side) {}
    double area() const override { return s * s; }  // no fake volume()
};
class Cube : public ThreeDShape {
    double s;
public:
    explicit Cube(double side) : s(side) {}
    double area() const override { return 6 * s * s; }
    double volume() const override { return s * s * s; }
};

// ================= DIP: depend on an abstraction, inject the detail =================
class Database {
public:
    virtual void save(const string& data) = 0;
    virtual ~Database() = default;
};
class MySQLDatabase : public Database {
public:
    void save(const string& d) override { cout << "MySQL INSERT: " << d << "\n"; }
};
class MongoDatabase : public Database {
public:
    void save(const string& d) override { cout << "Mongo insertOne: " << d << "\n"; }
};
class UserService {  // high-level: knows nothing about MySQL or Mongo
    Database& db;
public:
    explicit UserService(Database& d) : db(d) {}  // dependency injection
    void registerUser(const string& name) { db.save("user=" + name); }
};

int main() {
    SavingsAccount s;
    s.deposit(500);
    FixedDepositAccount fd;
    fd.deposit(10000);
    vector<WithdrawableAccount*> list = {&s};  // fd can't be added — compiler protects us
    monthEndWithdraw(list);

    Square sq(3); Cube cb(3);
    cout << "Square area " << sq.area() << ", cube volume " << cb.volume() << "\n";

    MySQLDatabase mysql; MongoDatabase mongo;
    UserService(mysql).registerUser("aditya");
    UserService(mongo).registerUser("rohit");
}
