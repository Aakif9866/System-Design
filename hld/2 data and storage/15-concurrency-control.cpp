// Seat booking: lost update (no control) vs pessimistic lock vs optimistic version check.
#include <atomic>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
using namespace std;

struct Seat { string owner; int version = 0; mutex m; };

int main() {
    const int USERS = 8;

    // 1) No concurrency control: check-then-act race (atomic so it's a logic bug, not undefined behaviour)
    {
        atomic<int> ownerId{-1}; atomic<int> successes{0};
        vector<thread> ts;
        for (int u = 0; u < USERS; u++) ts.emplace_back([&, u] {
            if (ownerId.load() == -1) {                 // everyone may see "free"...
                this_thread::sleep_for(chrono::milliseconds(1));
                ownerId.store(u);                       // ...and everyone "books" it
                successes++;
            }
        });
        for (auto& t : ts) t.join();
        cout << "No control:   " << successes << " users think they booked seat 12A (last writer user" << ownerId << " wins)\n";
    }

    // 2) Pessimistic: lock before reading
    {
        Seat seat; atomic<int> successes{0};
        vector<thread> ts;
        for (int u = 0; u < USERS; u++) ts.emplace_back([&, u] {
            lock_guard<mutex> lock(seat.m);             // like SELECT ... FOR UPDATE
            if (seat.owner.empty()) { seat.owner = "user" + to_string(u); successes++; }
        });
        for (auto& t : ts) t.join();
        cout << "Pessimistic:  " << successes << " booking, owner = " << seat.owner << "\n";
    }

    // 3) Optimistic: read version, then compare-and-swap at "commit"
    {
        atomic<int> version{0}; string owner; mutex ownerMutex;
        atomic<int> successes{0}, conflicts{0};
        vector<thread> ts;
        for (int u = 0; u < USERS; u++) ts.emplace_back([&, u] {
            int seen = version.load();                  // SELECT status, version
            if (seen != 0) { conflicts++; return; }     // already booked
            this_thread::sleep_for(chrono::milliseconds(1));
            // UPDATE ... SET version = seen+1 WHERE version = seen
            if (version.compare_exchange_strong(seen, seen + 1)) {
                lock_guard<mutex> g(ownerMutex); owner = "user" + to_string(u); successes++;
            } else conflicts++;                         // 0 rows updated -> someone else won
        });
        for (auto& t : ts) t.join();
        cout << "Optimistic:   " << successes << " booking, " << conflicts << " rejected, owner = " << owner << "\n";
    }
}
