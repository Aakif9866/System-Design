#include <atomic>
#include <iostream>
#include <map>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <thread>
#include <vector>
using namespace std;

// Read-heavy config store: many concurrent readers, rare writers
class ConfigStore {
    map<string, string> data{{"feature.darkMode", "on"}, {"rate.limit", "100"}};
    mutable shared_mutex m;
public:
    string get(const string& k) const {
        shared_lock<shared_mutex> lock(m);         // readers don't block each other
        auto it = data.find(k);
        return it == data.end() ? "" : it->second;
    }
    void set(const string& k, const string& v) {
        unique_lock<shared_mutex> lock(m);         // writer is exclusive
        data[k] = v;
    }
};

// Lock-free "max seen" using compare-and-swap
void updateMax(atomic<int>& maxSeen, int value) {
    int current = maxSeen.load();
    while (value > current && !maxSeen.compare_exchange_weak(current, value)) {
        // CAS failed: current now holds the newer value; loop re-checks
    }
}

int main() {
    ConfigStore config;
    atomic<int> reads{0};
    vector<thread> ts;
    for (int r = 0; r < 6; r++)
        ts.emplace_back([&] { for (int i = 0; i < 20000; i++) if (!config.get("rate.limit").empty()) reads++; });
    ts.emplace_back([&] { for (int i = 0; i < 50; i++) config.set("rate.limit", to_string(100 + i)); });
    for (auto& t : ts) t.join();
    cout << "reads completed: " << reads << ", final rate.limit = " << config.get("rate.limit") << "\n";

    atomic<int> maxLatency{0};
    vector<thread> ws;
    for (int t = 0; t < 4; t++)
        ws.emplace_back([&, t] { for (int i = 0; i < 1000; i++) updateMax(maxLatency, (i * 37 + t * 101) % 997); });
    for (auto& w : ws) w.join();
    cout << "max latency seen (lock-free CAS): " << maxLatency << " ms\n";
}
