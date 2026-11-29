// Tiny service registry: register, heartbeat, TTL expiry, round-robin lookup (client-side discovery).
#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <vector>
using namespace std;

struct Instance { string address; double lastHeartbeat; };

class ServiceRegistry {
    map<string, vector<Instance>> services;
    map<string, size_t> rr;
    double ttl;
public:
    explicit ServiceRegistry(double ttlSeconds) : ttl(ttlSeconds) {}

    void registerInstance(const string& svc, const string& addr, double now) {
        services[svc].push_back({addr, now});
        cout << "  [t=" << now << "] registered " << svc << " @ " << addr << "\n";
    }
    void heartbeat(const string& svc, const string& addr, double now) {
        for (auto& i : services[svc]) if (i.address == addr) i.lastHeartbeat = now;
    }
    void evictExpired(double now) {
        for (auto& [svc, list] : services)
            for (auto it = list.begin(); it != list.end();)
                if (now - it->lastHeartbeat > ttl) { cout << "  [t=" << now << "] evicted " << svc << " @ " << it->address << " (no heartbeat)\n"; it = list.erase(it); }
                else ++it;
    }
    optional<string> lookup(const string& svc) {
        auto& list = services[svc];
        if (list.empty()) return nullopt;
        return list[rr[svc]++ % list.size()].address;
    }
};

int main() {
    ServiceRegistry reg(10);   // 10 s lease
    reg.registerInstance("payment-service", "10.0.3.7:8080", 0);
    reg.registerInstance("payment-service", "10.0.3.8:8080", 0);
    reg.registerInstance("payment-service", "10.0.4.2:8080", 1);

    cout << "Order service looks up payment-service:";
    for (int i = 0; i < 4; i++) cout << " " << *reg.lookup("payment-service");
    cout << "\n";

    // 10.0.3.8 crashes and stops heartbeating; the others keep renewing
    for (double t = 5; t <= 15; t += 5) {
        reg.heartbeat("payment-service", "10.0.3.7:8080", t);
        reg.heartbeat("payment-service", "10.0.4.2:8080", t);
        reg.evictExpired(t);
    }
    cout << "After failure:";
    for (int i = 0; i < 4; i++) cout << " " << *reg.lookup("payment-service");
    cout << "\n";
}
