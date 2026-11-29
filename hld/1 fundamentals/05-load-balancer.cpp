// Four load-balancing algorithms behind one interface (Strategy pattern!).
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

struct Server { string name; int weight; int activeConnections = 0; bool healthy = true; };

class LoadBalancer {
public:
    virtual Server* pick(vector<Server>& pool, const string& clientIp) = 0;
    virtual string name() const = 0;
    virtual ~LoadBalancer() = default;
};

class RoundRobin : public LoadBalancer {
    size_t next = 0;
public:
    string name() const override { return "Round robin"; }
    Server* pick(vector<Server>& pool, const string&) override {
        for (size_t tries = 0; tries < pool.size(); tries++) {
            Server& s = pool[next++ % pool.size()];
            if (s.healthy) return &s;               // skip servers failing health checks
        }
        return nullptr;
    }
};

class WeightedRoundRobin : public LoadBalancer {
    int counter = 0;
public:
    string name() const override { return "Weighted round robin"; }
    Server* pick(vector<Server>& pool, const string&) override {
        int total = 0;
        for (auto& s : pool) if (s.healthy) total += s.weight;
        int slot = counter++ % total;
        for (auto& s : pool) {
            if (!s.healthy) continue;
            if (slot < s.weight) return &s;
            slot -= s.weight;
        }
        return nullptr;
    }
};

class IpHash : public LoadBalancer {
public:
    string name() const override { return "IP hash"; }
    Server* pick(vector<Server>& pool, const string& ip) override {
        return &pool[hash<string>{}(ip) % pool.size()];   // same IP -> same server (until N changes!)
    }
};

class LeastConnections : public LoadBalancer {
public:
    string name() const override { return "Least connections"; }
    Server* pick(vector<Server>& pool, const string&) override {
        Server* best = nullptr;
        for (auto& s : pool)
            if (s.healthy && (!best || s.activeConnections < best->activeConnections)) best = &s;
        return best;
    }
};

int main() {
    vector<unique_ptr<LoadBalancer>> algos;
    algos.push_back(make_unique<RoundRobin>());
    algos.push_back(make_unique<WeightedRoundRobin>());
    algos.push_back(make_unique<IpHash>());
    algos.push_back(make_unique<LeastConnections>());

    for (auto& lb : algos) {
        vector<Server> pool = {{"A", 1}, {"B", 3}, {"C", 1}};
        pool[2].healthy = (lb->name() != "Round robin");    // C is down for the round-robin demo
        cout << lb->name() << ": ";
        for (int i = 0; i < 8; i++) {
            Server* s = lb->pick(pool, "10.0.0." + to_string(i % 2));
            s->activeConnections += (i % 3 == 0) ? 3 : 1;   // some requests are heavier
            cout << s->name << " ";
        }
        cout << "\n";
    }
}
