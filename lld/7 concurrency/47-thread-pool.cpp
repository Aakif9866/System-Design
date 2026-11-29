#include <condition_variable>
#include <functional>
#include <future>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>
using namespace std;

class ThreadPool {
    vector<thread> workers;
    queue<function<void()>> tasks;
    mutex m;
    condition_variable cv;
    bool stopping = false;
public:
    explicit ThreadPool(size_t n) {
        for (size_t i = 0; i < n; i++)
            workers.emplace_back([this] {
                while (true) {
                    function<void()> task;
                    {
                        unique_lock<mutex> lk(m);
                        cv.wait(lk, [this] { return stopping || !tasks.empty(); });
                        if (stopping && tasks.empty()) return;     // drain first, then exit
                        task = std::move(tasks.front()); tasks.pop();
                    }
                    task();                                        // run outside the lock
                }
            });
    }

    template <typename F, typename... Args>
    auto submit(F f, Args... args) -> future<decltype(f(args...))> {
        using R = decltype(f(args...));
        auto task = make_shared<packaged_task<R()>>([f, args...] { return f(args...); });
        future<R> result = task->get_future();
        { lock_guard<mutex> lk(m); tasks.push([task] { (*task)(); }); }
        cv.notify_one();
        return result;
    }

    ~ThreadPool() {
        { lock_guard<mutex> lk(m); stopping = true; }
        cv.notify_all();
        for (auto& w : workers) w.join();
    }
};

long long sumRange(long long from, long long to) { long long s = 0; for (long long i = from; i < to; i++) s += i; return s; }

int main() {
    ThreadPool pool(4);
    const long long N = 40'000'000, CHUNKS = 8;

    vector<future<long long>> parts;
    for (long long c = 0; c < CHUNKS; c++) parts.push_back(pool.submit(sumRange, c * N / CHUNKS, (c + 1) * N / CHUNKS));

    long long total = 0;
    for (auto& f : parts) total += f.get();                        // blocks until each chunk is done
    cout << "sum of 0.." << N - 1 << " = " << total << " (expected " << (N - 1) * N / 2 << ")\n";

    auto greeting = pool.submit([](string name) { return "hello from the pool, " + name; }, string("Aditya"));
    cout << greeting.get() << "\n";
}
