#include <deque>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <string>
using namespace std;

class Clock { public: virtual double now() const = 0; virtual ~Clock() = default; };
class FakeClock : public Clock { public: double t = 0; double now() const override { return t; } };

class Limiter { public: virtual bool allow(double now) = 0; virtual ~Limiter() = default; };
class TokenBucket : public Limiter {
    double cap, rate, tokens, last = 0;
public:
    TokenBucket(double c, double perSec) : cap(c), rate(perSec), tokens(c) {}
    bool allow(double now) override {
        tokens = min(cap, tokens + (now - last) * rate); last = now;
        if (tokens >= 1) { tokens -= 1; return true; }
        return false;
    }
};
class SlidingWindowLog : public Limiter {
    size_t limit; double window; deque<double> log;
public:
    SlidingWindowLog(size_t l, double w) : limit(l), window(w) {}
    bool allow(double now) override {
        while (!log.empty() && log.front() <= now - window) log.pop_front();
        if (log.size() >= limit) return false;
        log.push_back(now); return true;
    }
};

class RateLimiterService {
    map<string, unique_ptr<Limiter>> limiters;
    map<string, string> tierOf;
    const Clock& clock;
    mutex m;
    unique_ptr<Limiter> create(const string& tier) {          // factory per tier
        if (tier == "premium") return make_unique<TokenBucket>(10, 100.0 / 60);
        return make_unique<SlidingWindowLog>(5, 60);
    }
public:
    explicit RateLimiterService(const Clock& c) : clock(c) {}
    void setTier(const string& client, const string& tier) { tierOf[client] = tier; }
    bool allow(const string& client) {
        lock_guard<mutex> g(m);
        auto& l = limiters[client];
        if (!l) l = create(tierOf.count(client) ? tierOf[client] : "free");
        return l->allow(clock.now());
    }
};

int main() {
    FakeClock clock;
    RateLimiterService svc(clock);
    svc.setTier("acme", "premium");

    for (string client : {"bob", "acme"}) {
        cout << client << ": ";
        for (int i = 0; i < 12; i++) cout << (svc.allow(client) ? '+' : '.');
        cout << "\n";
    }
    clock.t = 61;                                             // jump time forward: no sleeping in tests
    cout << "after 61s, bob: " << (svc.allow("bob") ? "allowed" : "blocked") << "\n";
}
