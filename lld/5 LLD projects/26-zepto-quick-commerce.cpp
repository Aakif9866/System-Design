#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>
using namespace std;

// ---------- Replenish strategy ----------
class ReplenishStrategy { public: virtual void replenish(map<string, int>& stock) = 0; virtual ~ReplenishStrategy() = default; };
class ThresholdReplenish : public ReplenishStrategy {
    int threshold, refill;
public:
    ThresholdReplenish(int t, int r) : threshold(t), refill(r) {}
    void replenish(map<string, int>& stock) override {
        for (auto& [sku, qty] : stock) if (qty < threshold) { qty += refill; cout << "    restocked " << sku << " -> " << qty << "\n"; }
    }
};

class DarkStore {
public:
    string name; double x, y;
    map<string, int> stock;
    unique_ptr<ReplenishStrategy> replenisher;
    DarkStore(string n, double px, double py) : name(std::move(n)), x(px), y(py) {}
    double distanceTo(double ux, double uy) const { return hypot(x - ux, y - uy); }
    int available(const string& sku) const { auto it = stock.find(sku); return it == stock.end() ? 0 : it->second; }
    void take(const string& sku, int q) { stock[sku] -= q; }   // ponytail: single-threaded; real stock needs atomic decrement/DB lock
};

class DarkStoreManager {
    vector<unique_ptr<DarkStore>> stores;
    DarkStoreManager() = default;
public:
    static DarkStoreManager& get() { static DarkStoreManager m; return m; }
    DarkStore* add(const string& n, double x, double y) { stores.push_back(make_unique<DarkStore>(n, x, y)); return stores.back().get(); }
    vector<DarkStore*> nearby(double ux, double uy, double radius) {
        vector<DarkStore*> out;
        for (auto& s : stores) if (s->distanceTo(ux, uy) <= radius) out.push_back(s.get());
        sort(out.begin(), out.end(), [&](DarkStore* a, DarkStore* b) { return a->distanceTo(ux, uy) < b->distanceTo(ux, uy); });
        return out;
    }
    void runReplenish() { for (auto& s : stores) if (s->replenisher) s->replenisher->replenish(s->stock); }
};

struct User { string name; double x, y; };

class OrderManager {
public:
    void placeOrder(const User& u, map<string, int> wanted) {
        cout << "Order by " << u.name << "\n";
        auto stores = DarkStoreManager::get().nearby(u.x, u.y, 5.0);

        // 1) Prefer a single store that has everything
        for (auto* s : stores) {
            bool all = all_of(wanted.begin(), wanted.end(), [&](auto& w) { return s->available(w.first) >= w.second; });
            if (all) {
                for (auto& [sku, q] : wanted) s->take(sku, q);
                cout << "  single shipment from " << s->name << " (partner: Rider-1)\n";
                return;
            }
        }
        // 2) Otherwise split greedily, nearest store first
        map<string, map<string, int>> shipments;
        for (auto* s : stores)
            for (auto& [sku, q] : wanted) {
                int take = min(q, s->available(sku));
                if (take > 0) { s->take(sku, take); shipments[s->name][sku] += take; q -= take; }
            }
        int rider = 1;
        for (auto& [store, items] : shipments) {
            cout << "  shipment from " << store << " (partner: Rider-" << rider++ << "):";
            for (auto& [sku, q] : items) cout << " " << sku << " x" << q;
            cout << "\n";
        }
        for (auto& [sku, q] : wanted) if (q > 0) cout << "  could not fulfil " << sku << " x" << q << "\n";
    }
};

int main() {
    auto& dm = DarkStoreManager::get();
    DarkStore* a = dm.add("Store-A", 1, 1);
    a->stock = {{"milk", 5}, {"bread", 1}};
    a->replenisher = make_unique<ThresholdReplenish>(3, 10);
    DarkStore* b = dm.add("Store-B", 3, 2);
    b->stock = {{"bread", 4}, {"eggs", 12}};
    dm.add("Store-Far", 40, 40)->stock = {{"eggs", 100}};

    OrderManager om;
    om.placeOrder({"Riya", 0, 0}, {{"milk", 2}, {"bread", 1}});            // Store-A alone
    om.placeOrder({"Kabir", 2, 1}, {{"milk", 1}, {"bread", 3}, {"eggs", 6}}); // must split

    cout << "Nightly replenish:\n";
    dm.runReplenish();
}
