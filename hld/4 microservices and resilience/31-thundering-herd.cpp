// Cache stampede: 50 concurrent misses with and without single-flight request coalescing.
#include <atomic>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>
using namespace std;

atomic<int> dbQueries{0};
string loadFromDb() { dbQueries++; this_thread::sleep_for(chrono::milliseconds(50)); return "Coldplay: 3 seats left"; }

// Naive cache-aside: every miss goes to the DB
class NaiveCache {
    mutex m; optional<string> value;
public:
    string get() {
        { lock_guard<mutex> g(m); if (value) return *value; }
        string v = loadFromDb();                      // 50 threads all get here
        lock_guard<mutex> g(m); value = v; return v;
    }
};

// Single-flight: first miss loads, everyone else waits for that result
class SingleFlightCache {
    mutex m; condition_variable cv; optional<string> value; bool loading = false;
public:
    string get() {
        unique_lock<mutex> lk(m);
        if (value) return *value;
        if (loading) { cv.wait(lk, [&] { return value.has_value(); }); return *value; }
        loading = true;
        lk.unlock();
        string v = loadFromDb();                      // only ONE thread does this
        lk.lock();
        value = v; loading = false;
        cv.notify_all();
        return v;
    }
};

template <typename Cache>
void stampede(const string& label) {
    Cache cache; dbQueries = 0;
    vector<thread> ts;
    for (int i = 0; i < 50; i++) ts.emplace_back([&] { cache.get(); });
    for (auto& t : ts) t.join();
    cout << label << ": 50 concurrent requests -> " << dbQueries << " DB queries\n";
}

int main() {
    stampede<NaiveCache>("Naive cache-aside ");
    stampede<SingleFlightCache>("Single-flight     ");
}
