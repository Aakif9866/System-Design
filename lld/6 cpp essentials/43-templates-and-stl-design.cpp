#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

// Generic repository: one implementation for every entity type
template <typename T>
class Repository {
    unordered_map<int, T> items;
    int nextId = 1;
public:
    int add(const T& item) { items[nextId] = item; return nextId++; }
    optional<T> find(int id) const { auto it = items.find(id); if (it == items.end()) return nullopt; return it->second; }
    vector<T> all() const { vector<T> v; for (auto& [id, t] : items) v.push_back(t); return v; }
};

struct User { string name; int age; };
struct Order { string item; double amount; };

// Policy-based design: the pricing strategy is a template parameter (compile-time Strategy)
struct NoDiscount { static double apply(double x) { return x; } };
struct FestiveDiscount { static double apply(double x) { return x * 0.8; } };

template <typename DiscountPolicy>
double checkout(const vector<Order>& orders) {
    double total = accumulate(orders.begin(), orders.end(), 0.0, [](double s, const Order& o) { return s + o.amount; });
    return DiscountPolicy::apply(total);
}

int main() {
    Repository<User> users;
    users.add({"Riya", 24}); users.add({"Kabir", 31}); users.add({"Meera", 19});
    Repository<Order> orders;
    orders.add({"Book", 499}); orders.add({"Headphones", 2999});

    // STL algorithms instead of hand-written loops
    auto list = users.all();
    sort(list.begin(), list.end(), [](const User& a, const User& b) { return a.age < b.age; });
    cout << "Users by age:";
    for (auto& u : list) cout << " " << u.name << "(" << u.age << ")";
    cout << "\nAdults: " << count_if(list.begin(), list.end(), [](const User& u) { return u.age >= 21; }) << "\n";

    if (auto u = users.find(2)) cout << "find(2) -> " << u->name << "\n";
    cout << "find(9) -> " << (users.find(9) ? "found" : "not found") << "\n";

    cout << "Normal checkout: Rs " << checkout<NoDiscount>(orders.all()) << "\n";
    cout << "Festive checkout: Rs " << checkout<FestiveDiscount>(orders.all()) << "\n";

    map<string, int> wordCount;      // ordered map: printed alphabetically
    for (string w : {"cache", "queue", "cache", "shard", "queue", "cache"}) wordCount[w]++;
    for (auto& [w, c] : wordCount) cout << w << "=" << c << " ";
    cout << "\n";
}
