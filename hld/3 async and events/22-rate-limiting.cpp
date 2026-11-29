// Token bucket vs fixed window vs sliding window log, on the same request pattern.
#include <deque>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class RateLimiter {
public:
    virtual bool allow(double nowSec) = 0;
    virtual string name() const = 0;
    virtual ~RateLimiter() = default;
};

class TokenBucket : public RateLimiter {
    double capacity, refillPerSec, tokens, last = 0;
public:
    TokenBucket(double cap, double rate) : capacity(cap), refillPerSec(rate), tokens(cap) {}
    string name() const override { return "Token bucket   "; }
    bool allow(double now) override {
        tokens = min(capacity, tokens + (now - last) * refillPerSec);   // lazy refill
        last = now;
        if (tokens >= 1) { tokens -= 1; return true; }
        return false;
    }
};

class FixedWindow : public RateLimiter {
    int limit; double window; long currentWindow = -1; int count = 0;
public:
    FixedWindow(int l, double w) : limit(l), window(w) {}
    string name() const override { return "Fixed window   "; }
    bool allow(double now) override {
        long w = (long)(now / window);
        if (w != currentWindow) { currentWindow = w; count = 0; }
        return ++count <= limit;
    }
};

class SlidingWindowLog : public RateLimiter {
    int limit; double window; deque<double> log;
public:
    SlidingWindowLog(int l, double w) : limit(l), window(w) {}
    string name() const override { return "Sliding log    "; }
    bool allow(double now) override {
        while (!log.empty() && log.front() <= now - window) log.pop_front();
        if ((int)log.size() >= limit) return false;
        log.push_back(now);
        return true;
    }
};

int main() {
    // Limit: ~5 requests per 1 second. Burst of 6 just before t=1, burst of 6 just after.
    vector<double> times;
    for (int i = 0; i < 6; i++) times.push_back(0.90 + i * 0.01);
    for (int i = 0; i < 6; i++) times.push_back(1.00 + i * 0.01);

    vector<unique_ptr<RateLimiter>> limiters;
    limiters.push_back(make_unique<TokenBucket>(5, 5));
    limiters.push_back(make_unique<FixedWindow>(5, 1.0));
    limiters.push_back(make_unique<SlidingWindowLog>(5, 1.0));

    cout << "12 requests between t=0.90s and t=1.05s (limit 5/sec)\n";
    for (auto& rl : limiters) {
        int ok = 0;
        cout << rl->name() << " ";
        for (double t : times) { bool a = rl->allow(t); ok += a; cout << (a ? '+' : '.'); }
        cout << "  allowed " << ok << (ok > 6 ? "  <- boundary burst!" : "") << "\n";
    }
}
