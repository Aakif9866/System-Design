#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

struct Item { string name, category; double price; };
struct Cart {
    vector<Item> items;
    string bank;
    bool loyalMember = false;
    double discount = 0;
    double original() const { double t = 0; for (auto& i : items) t += i.price; return t; }
    double current() const { return max(0.0, original() - discount); }
};

// ---------- Strategy: how much ----------
class DiscountStrategy { public: virtual double calculate(double base) const = 0; virtual ~DiscountStrategy() = default; };
class FlatDiscount : public DiscountStrategy {
    double amt;
public:
    explicit FlatDiscount(double a) : amt(a) {}
    double calculate(double) const override { return amt; }
};
class PercentDiscount : public DiscountStrategy {
    double pct;
public:
    explicit PercentDiscount(double p) : pct(p) {}
    double calculate(double base) const override { return base * pct / 100; }
};
class PercentWithCap : public DiscountStrategy {
    double pct, cap;
public:
    PercentWithCap(double p, double c) : pct(p), cap(c) {}
    double calculate(double base) const override { return min(cap, base * pct / 100); }
};

// ---------- Chain of Responsibility: when ----------
class Coupon {
    Coupon* next = nullptr;
protected:
    unique_ptr<DiscountStrategy> strategy;
public:
    explicit Coupon(unique_ptr<DiscountStrategy> s) : strategy(std::move(s)) {}
    void setNext(Coupon* n) { next = n; }
    void apply(Cart& cart) {
        if (isApplicable(cart)) {
            double d = min(cart.current(), strategy->calculate(base(cart)));
            cart.discount += d;
            cout << "  " << name() << ": -Rs " << d << "\n";
            if (!combinable()) return;               // stop the chain
        }
        if (next) next->apply(cart);
    }
    virtual ~Coupon() = default;
protected:
    virtual string name() const = 0;
    virtual bool isApplicable(const Cart& c) const = 0;
    virtual double base(const Cart& c) const { return c.current(); }
    virtual bool combinable() const { return true; }
};

class SeasonalOffer : public Coupon {
    string category;
public:
    SeasonalOffer(double pct, string cat) : Coupon(make_unique<PercentDiscount>(pct)), category(std::move(cat)) {}
protected:
    string name() const override { return "Seasonal (" + category + ")"; }
    bool isApplicable(const Cart& c) const override {
        return any_of(c.items.begin(), c.items.end(), [&](const Item& i) { return i.category == category; });
    }
    double base(const Cart& c) const override {          // only items of that category
        double t = 0; for (auto& i : c.items) if (i.category == category) t += i.price; return t;
    }
};
class LoyaltyDiscount : public Coupon {
public:
    LoyaltyDiscount() : Coupon(make_unique<FlatDiscount>(200)) {}
protected:
    string name() const override { return "Loyalty"; }
    bool isApplicable(const Cart& c) const override { return c.loyalMember && c.current() > 2000; }
};
class BankingCoupon : public Coupon {
    string bank;
public:
    BankingCoupon(string b, double pct, double cap) : Coupon(make_unique<PercentWithCap>(pct, cap)), bank(std::move(b)) {}
protected:
    string name() const override { return bank + " bank offer"; }
    bool isApplicable(const Cart& c) const override { return c.bank == bank; }
    bool combinable() const override { return false; }   // bank offers end the chain
};
class BulkPurchase : public Coupon {
public:
    BulkPurchase() : Coupon(make_unique<FlatDiscount>(100)) {}
protected:
    string name() const override { return "Bulk purchase"; }
    bool isApplicable(const Cart& c) const override { return c.items.size() >= 3; }
};

class CouponManager {
    vector<unique_ptr<Coupon>> chain;
    CouponManager() = default;
public:
    static CouponManager& get() { static CouponManager m; return m; }
    void add(unique_ptr<Coupon> c) {
        if (!chain.empty()) chain.back()->setNext(c.get());
        chain.push_back(std::move(c));
    }
    void applyAll(Cart& cart) {
        cout << "Cart total Rs " << cart.original() << "\n";
        if (!chain.empty()) chain.front()->apply(cart);
        cout << "Final payable Rs " << cart.current() << "\n\n";
    }
};

int main() {
    auto& cm = CouponManager::get();
    cm.add(make_unique<SeasonalOffer>(10, "Clothing"));
    cm.add(make_unique<LoyaltyDiscount>());
    cm.add(make_unique<BankingCoupon>("HDFC", 15, 500));
    cm.add(make_unique<BulkPurchase>());               // skipped when HDFC applied

    Cart a{{{"Jeans", "Clothing", 2000}, {"Headphones", "Electronics", 3000}, {"T-shirt", "Clothing", 500}}, "HDFC", true};
    cm.applyAll(a);

    Cart b{{{"Book", "Books", 400}, {"Pen", "Stationery", 50}, {"Bag", "Accessories", 900}}, "SBI", false};
    cm.applyAll(b);
}
