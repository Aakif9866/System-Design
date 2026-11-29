#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

struct MenuItem { string code, name; double price; };

class Restaurant {
public:
    string name, location;
    vector<MenuItem> menu;
    Restaurant(string n, string l) : name(std::move(n)), location(std::move(l)) {}
};

// ---------- Singleton registry ----------
class RestaurantManager {
    vector<unique_ptr<Restaurant>> restaurants;
    RestaurantManager() = default;
public:
    static RestaurantManager& get() { static RestaurantManager m; return m; }
    Restaurant* add(const string& n, const string& loc) { restaurants.push_back(make_unique<Restaurant>(n, loc)); return restaurants.back().get(); }
    vector<Restaurant*> searchByLocation(const string& loc) {
        vector<Restaurant*> out;
        for (auto& r : restaurants) if (r->location == loc) out.push_back(r.get());
        return out;
    }
};

// ---------- Cart ----------
class Cart {
    Restaurant* restaurant = nullptr;
    vector<MenuItem> items;
public:
    void add(Restaurant* r, const MenuItem& m) {
        if (restaurant && restaurant != r) throw runtime_error("Cart has items from another restaurant");
        restaurant = r; items.push_back(m);
    }
    double total() const { double t = 0; for (auto& i : items) t += i.price; return t; }
    bool empty() const { return items.empty(); }
    Restaurant* getRestaurant() const { return restaurant; }
    void clear() { items.clear(); restaurant = nullptr; }
};

struct User { string name, address; Cart cart; };

// ---------- Strategy: payment ----------
class PaymentStrategy { public: virtual bool pay(double amt) = 0; virtual ~PaymentStrategy() = default; };
class UpiPayment  : public PaymentStrategy { string vpa; public: explicit UpiPayment(string v) : vpa(std::move(v)) {} bool pay(double a) override { cout << "  Paid Rs " << a << " via UPI " << vpa << "\n"; return true; } };
class CardPayment : public PaymentStrategy { public: bool pay(double a) override { cout << "  Paid Rs " << a << " via card\n"; return true; } };

// ---------- Orders ----------
class Order {
protected:
    static inline int nextId = 1;
public:
    int id; User& user; Restaurant* restaurant; double total; string schedule;
    Order(User& u, const string& when) : id(nextId++), user(u), restaurant(u.cart.getRestaurant()), total(u.cart.total()), schedule(when) {}
    virtual string type() const = 0;
    virtual double fee() const = 0;
    bool pay(PaymentStrategy& p) { return p.pay(total + fee()); }
    virtual ~Order() = default;
};
class DeliveryOrder : public Order { public: using Order::Order; string type() const override { return "Delivery to " + user.address; } double fee() const override { return 40; } };
class PickupOrder   : public Order { public: using Order::Order; string type() const override { return "Pickup at " + restaurant->name; } double fee() const override { return 0; } };

// ---------- Factory ----------
class OrderFactory {
public:
    virtual unique_ptr<Order> create(User& u, const string& type) = 0;
    virtual ~OrderFactory() = default;
};
class NowOrderFactory : public OrderFactory {
public:
    unique_ptr<Order> create(User& u, const string& type) override {
        if (type == "delivery") return make_unique<DeliveryOrder>(u, "now");
        return make_unique<PickupOrder>(u, "now");
    }
};
class ScheduledOrderFactory : public OrderFactory {
    string when;
public:
    explicit ScheduledOrderFactory(string w) : when(std::move(w)) {}
    unique_ptr<Order> create(User& u, const string& type) override {
        if (type == "delivery") return make_unique<DeliveryOrder>(u, when);
        return make_unique<PickupOrder>(u, when);
    }
};

class OrderManager {
    vector<unique_ptr<Order>> orders;
    OrderManager() = default;
public:
    static OrderManager& get() { static OrderManager m; return m; }
    void add(unique_ptr<Order> o) { orders.push_back(std::move(o)); }
    size_t count() const { return orders.size(); }
};

// ---------- Facade ----------
class ZomatoApp {
public:
    void checkout(User& u, OrderFactory& factory, const string& type, PaymentStrategy& pay) {
        if (u.cart.empty()) { cout << "Cart is empty\n"; return; }
        auto order = factory.create(u, type);
        cout << "Order #" << order->id << " | " << order->type() << " | " << order->schedule << "\n";
        if (!order->pay(pay)) { cout << "  Payment failed\n"; return; }
        cout << "  Notification to " << u.name << ": order confirmed!\n";
        OrderManager::get().add(std::move(order));
        u.cart.clear();
    }
};

int main() {
    auto& rm = RestaurantManager::get();
    Restaurant* bikanervala = rm.add("Bikanervala", "Delhi");
    bikanervala->menu = {{"P1", "Chole Bhature", 180}, {"P2", "Lassi", 90}};
    Restaurant* haldiram = rm.add("Haldiram", "Delhi");
    haldiram->menu = {{"H1", "Raj Kachori", 150}};

    User u{"Aakash", "Sector 62, Noida", {}};
    auto found = rm.searchByLocation("Delhi");
    cout << found.size() << " restaurants in Delhi\n";

    u.cart.add(bikanervala, bikanervala->menu[0]);
    u.cart.add(bikanervala, bikanervala->menu[1]);
    try { u.cart.add(haldiram, haldiram->menu[0]); }
    catch (const exception& e) { cout << "Rejected: " << e.what() << "\n"; }

    ZomatoApp app;
    NowOrderFactory now;
    UpiPayment upi("aakash@okicici");
    app.checkout(u, now, "delivery", upi);

    u.cart.add(haldiram, haldiram->menu[0]);
    ScheduledOrderFactory later("tomorrow 8pm");
    CardPayment card;
    app.checkout(u, later, "pickup", card);

    cout << "Total orders: " << OrderManager::get().count() << "\n";
}
