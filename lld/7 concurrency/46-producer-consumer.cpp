#include <condition_variable>
#include <iostream>
#include <mutex>
#include <optional>
#include <queue>
#include <string>
#include <thread>
#include <vector>
using namespace std;

template <typename T>
class BoundedQueue {
    queue<T> q;
    size_t capacity;
    bool closed = false;
    mutex m;
    condition_variable notFull, notEmpty;
public:
    explicit BoundedQueue(size_t cap) : capacity(cap) {}

    bool push(T item) {
        unique_lock<mutex> lk(m);
        notFull.wait(lk, [&] { return q.size() < capacity || closed; });   // back-pressure
        if (closed) return false;
        q.push(std::move(item));
        notEmpty.notify_one();
        return true;
    }
    optional<T> pop() {
        unique_lock<mutex> lk(m);
        notEmpty.wait(lk, [&] { return !q.empty() || closed; });
        if (q.empty()) return nullopt;                                       // closed and drained
        T item = std::move(q.front()); q.pop();
        notFull.notify_one();
        return item;
    }
    void close() {
        lock_guard<mutex> lk(m);
        closed = true;
        notFull.notify_all(); notEmpty.notify_all();
    }
};

int main() {
    BoundedQueue<string> orders(3);
    mutex printMutex;
    auto say = [&](const string& s) { lock_guard<mutex> g(printMutex); cout << s << "\n"; };

    vector<thread> consumers;
    for (int c = 1; c <= 2; c++)
        consumers.emplace_back([&, c] {
            while (auto order = orders.pop()) {
                this_thread::sleep_for(chrono::milliseconds(15));    // "cooking"
                say("  chef " + to_string(c) + " cooked " + *order);
            }
            say("  chef " + to_string(c) + " goes home");
        });

    vector<thread> producers;
    for (int p = 1; p <= 2; p++)
        producers.emplace_back([&, p] {
            for (int i = 1; i <= 4; i++) {
                string o = "order-" + to_string(p) + "." + to_string(i);
                orders.push(o);                                      // blocks while 3 orders are waiting
                say("waiter " + to_string(p) + " queued " + o);
            }
        });

    for (auto& t : producers) t.join();
    orders.close();                                                  // no more orders: let chefs drain and exit
    for (auto& t : consumers) t.join();
}
