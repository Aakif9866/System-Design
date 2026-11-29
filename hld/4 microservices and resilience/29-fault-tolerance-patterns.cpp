// Circuit breaker + retry with exponential backoff + bulkhead (semaphore), on a flaky dependency.
#include <functional>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
using namespace std;

// ---------- Circuit breaker ----------
class CircuitBreaker {
    enum class State { Closed, Open, HalfOpen } state = State::Closed;
    int failures = 0, threshold; double openedAt = 0, coolDown;
    static string str(State s) { return s == State::Closed ? "CLOSED" : s == State::Open ? "OPEN" : "HALF-OPEN"; }
    void to(State s, double now) { if (s != state) cout << "    [breaker] " << str(state) << " -> " << str(s) << " at t=" << now << "\n"; state = s; }
public:
    CircuitBreaker(int t, double cd) : threshold(t), coolDown(cd) {}
    string call(double now, const function<string()>& fn, const string& fallback) {
        if (state == State::Open) {
            if (now - openedAt < coolDown) return fallback + " (fast-fail)";
            to(State::HalfOpen, now);
        }
        try {
            string r = fn();
            failures = 0; to(State::Closed, now);
            return r;
        } catch (const exception&) {
            if (state == State::HalfOpen || ++failures >= threshold) { to(State::Open, now); openedAt = now; }
            return fallback;
        }
    }
};

// ---------- Retry with exponential backoff ----------
string withRetry(int maxAttempts, const function<string()>& fn) {
    double delay = 0.1;
    for (int a = 1;; a++) {
        try { return fn(); }
        catch (const exception& e) {
            if (a == maxAttempts) throw;
            cout << "      retry " << a << " failed (" << e.what() << "), backoff " << delay << "s\n";
            delay *= 2;                       // + random jitter in real code
        }
    }
}

// ---------- Bulkhead: cap concurrent calls per dependency ----------
class Bulkhead {
    int available;
public:
    explicit Bulkhead(int max) : available(max) {}
    bool tryAcquire() { if (available == 0) return false; available--; return true; }
    void release() { available++; }
};

int main() {
    mt19937 rng(3);
    bool paymentDown = false;
    auto payment = [&]() -> string {
        if (paymentDown || uniform_int_distribution<int>(0, 9)(rng) < 3) throw runtime_error("timeout");
        return "payment OK";
    };

    cout << "== Retry handles transient blips ==\n";
    for (int i = 0; i < 3; i++) cout << "  " << withRetry(3, payment) << "\n";

    cout << "== Circuit breaker when payment-service goes down at t=3 ==\n";
    CircuitBreaker cb(3, 5.0);
    for (double t = 0; t <= 14; t += 1) {
        paymentDown = (t >= 3 && t < 9);
        string r = cb.call(t, payment, "fallback: 'payment pending'");   // breaker logs transitions first
        cout << "  t=" << t << ": " << r << "\n";
    }

    cout << "== Bulkhead: max 2 concurrent calls to recommendations ==\n";
    Bulkhead recos(2);
    for (int req = 1; req <= 4; req++)
        cout << "  request " << req << ": " << (recos.tryAcquire() ? "admitted" : "rejected (pool full, checkout unaffected)") << "\n";
}
