#include <iostream>
#include <mutex>
#include <string>
#include <vector>
using namespace std;

struct Item { string name; double price; };

class Cart {
    vector<Item> items;
    mutable bool totalCached = false;   // cache can change inside const methods
    mutable double cachedTotal = 0;
public:
    void add(Item item) { items.push_back(std::move(item)); totalCached = false; }   // take by value, move in

    double total() const {                          // const: callable on const Cart&
        if (!totalCached) {
            cachedTotal = 0;
            for (const auto& i : items) cachedTotal += i.price;   // const& in loops: no copies
            totalCached = true;
        }
        return cachedTotal;
    }
    const vector<Item>& view() const { return items; }   // read-only access to internals
};

void printReceipt(const Cart& cart) {              // read-only parameter, no copy
    for (const auto& i : cart.view()) cout << "  " << i.name << " Rs " << i.price << "\n";
    cout << "  total Rs " << cart.total() << "\n";
    // cart.add({"hack", 0});   <- compile error: add() is not const
}

void applyCoupon(Cart& cart) { cart.add({"Coupon", -100}); }   // non-const ref: modifies the caller's cart

int main() {
    Cart cart;
    cart.add({"Keyboard", 1999});
    cart.add({"Mouse", 699});
    applyCoupon(cart);
    printReceipt(cart);

    const int limit = 5;
    const int* p = &limit;      // pointer to const int
    int x = 10, y = 20;
    int* const q = &x;          // const pointer to int
    *q = 11;                    // ok: value may change
    // q = &y;                  <- error: q can't be re-pointed
    cout << "*p=" << *p << " x=" << x << " y=" << y << "\n";
}
