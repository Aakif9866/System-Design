#include <atomic>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>
using namespace std;

int main() {
    const int THREADS = 8, INCREMENTS = 100000;

    // 1) atomic counter: correct without a mutex
    atomic<int> atomicCounter{0};
    // 2) mutex-protected counter + invariant across two variables
    int total = 0, operations = 0;
    mutex m;

    vector<thread> ts;
    for (int t = 0; t < THREADS; t++)
        ts.emplace_back([&] {
            for (int i = 0; i < INCREMENTS; i++) {
                atomicCounter++;
                lock_guard<mutex> lock(m);      // both variables change together
                total += 2;
                operations++;
            }
        });
    for (auto& t : ts) t.join();
    cout << "atomic counter: " << atomicCounter << " (expected " << THREADS * INCREMENTS << ")\n";
    cout << "total=" << total << " operations=" << operations << " invariant total==2*ops: " << boolalpha << (total == 2 * operations) << "\n";

    // 3) condition variable: worker waits until main says "go"
    bool ready = false;
    condition_variable cv;
    thread worker([&] {
        unique_lock<mutex> lk(m);
        cv.wait(lk, [&] { return ready; });     // predicate guards against spurious wake-ups
        cout << "worker: got the signal, starting job\n";
    });
    {
        lock_guard<mutex> lk(m);
        ready = true;
        cout << "main: config loaded, notifying worker\n";
    }
    cv.notify_one();
    worker.join();
}
