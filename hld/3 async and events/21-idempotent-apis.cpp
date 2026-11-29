// Idempotency-Key handling for POST /payments, safe under concurrent duplicates.
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
using namespace std;

enum class Status { InProgress, Completed };
struct Record { Status status; size_t requestHash; string response; };

class PaymentService {
    unordered_map<string, Record> keys;   // real life: Redis SET NX with TTL, or a DB unique index
    mutex m;
    int charges = 0;
public:
    string post(const string& key, int amount) {
        size_t reqHash = hash<string>{}(to_string(amount));
        {
            lock_guard<mutex> g(m);                                      // atomic check-and-insert
            auto it = keys.find(key);
            if (it != keys.end()) {
                if (it->second.requestHash != reqHash) return "422 key reused with different body";
                if (it->second.status == Status::InProgress) return "409 still processing";
                return it->second.response + " (replayed)";
            }
            keys[key] = {Status::InProgress, reqHash, ""};
        }
        this_thread::sleep_for(chrono::milliseconds(20));                // talk to the bank...
        string resp;
        {
            lock_guard<mutex> g(m);
            resp = "201 charged Rs " + to_string(amount) + " (txn " + to_string(++charges) + ")";
            keys[key] = {Status::Completed, reqHash, resp};
        }
        return resp;
    }
    int totalCharges() { lock_guard<mutex> g(m); return charges; }
};

int main() {
    PaymentService svc;

    // User double-clicks: 5 concurrent requests with the same key
    vector<thread> clicks;
    vector<string> results(5);
    for (int i = 0; i < 5; i++) clicks.emplace_back([&, i] { results[i] = svc.post("key-7f3c", 500); });
    for (auto& t : clicks) t.join();
    for (auto& r : results) cout << "  " << r << "\n";

    cout << "Network retry later: " << svc.post("key-7f3c", 500) << "\n";
    cout << "Same key, different amount: " << svc.post("key-7f3c", 900) << "\n";
    cout << "New payment, new key: " << svc.post("key-a91b", 250) << "\n";
    cout << "Customer was charged " << svc.totalCharges() << " times for 2 real payments\n";
}
