// CQRS: commands update a normalised write model and emit events; a projector builds a read model.
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;

struct OrderPlaced { int orderId; string user; string item; int price; };

// ---------- Write side ----------
class EventBus {
    vector<function<void(const OrderPlaced&)>> subs;
public:
    void subscribe(function<void(const OrderPlaced&)> f) { subs.push_back(std::move(f)); }
    void publish(const OrderPlaced& e) { for (auto& s : subs) s(e); }   // real life: Kafka, async
};

class OrderCommandHandler {
    map<int, OrderPlaced> writeDb;   // normalised source of truth
    EventBus& bus; int nextId = 100;
public:
    explicit OrderCommandHandler(EventBus& b) : bus(b) {}
    int placeOrder(const string& user, const string& item, int price) {
        if (price <= 0) throw invalid_argument("invalid price");   // validation lives on the command side
        OrderPlaced e{nextId++, user, item, price};
        writeDb[e.orderId] = e;
        bus.publish(e);
        return e.orderId;
    }
};

// ---------- Read side ----------
struct UserSummary { int orders = 0; int totalSpent = 0; vector<string> recentItems; };

class OrderQueryService {
    map<string, UserSummary> readDb;   // denormalised: exactly what the "My account" screen needs
public:
    void project(const OrderPlaced& e) {
        auto& s = readDb[e.user];
        s.orders++; s.totalSpent += e.price;
        s.recentItems.insert(s.recentItems.begin(), e.item);
        if (s.recentItems.size() > 3) s.recentItems.pop_back();
    }
    const UserSummary& summary(const string& user) { return readDb[user]; }   // O(1), no joins
};

int main() {
    EventBus bus;
    OrderCommandHandler commands(bus);
    OrderQueryService queries;
    bus.subscribe([&](const OrderPlaced& e) { queries.project(e); });

    commands.placeOrder("riya", "Headphones", 2999);
    commands.placeOrder("riya", "Book: DDIA", 899);
    commands.placeOrder("kabir", "Keyboard", 1999);
    commands.placeOrder("riya", "Mouse", 699);
    commands.placeOrder("riya", "Monitor", 12999);

    auto& s = queries.summary("riya");
    cout << "riya: " << s.orders << " orders, Rs " << s.totalSpent << " spent, recent:";
    for (auto& i : s.recentItems) cout << " [" << i << "]";
    cout << "\n";
}
