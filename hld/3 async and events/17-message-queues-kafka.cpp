// A mini Kafka: topic with partitions, key-based partitioning, consumer groups with offsets.
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;

struct Message { string key, value; };

class Topic {
    vector<vector<Message>> partitions;            // append-only logs
public:
    explicit Topic(int p) : partitions(p) {}
    int produce(const Message& m) {
        int p = hash<string>{}(m.key) % partitions.size();   // same key -> same partition -> ordered
        partitions[p].push_back(m);
        return p;
    }
    int partitionCount() const { return (int)partitions.size(); }
    const vector<Message>& log(int p) const { return partitions[p]; }
};

class ConsumerGroup {
    string name;
    map<int, size_t> offsets;                      // committed offset per partition (owned by the group)
public:
    explicit ConsumerGroup(string n) : name(std::move(n)) {}
    // Each consumer in the group owns a subset of partitions
    void poll(const Topic& t, int consumers) {
        for (int c = 0; c < consumers; c++)
            for (int p = c; p < t.partitionCount(); p += consumers) {
                auto& log = t.log(p);
                for (size_t& off = offsets[p]; off < log.size(); off++)   // process, then commit (at-least-once)
                    cout << "  [" << name << "/consumer" << c << "] P" << p << "@" << off << " " << log[off].key << ": " << log[off].value << "\n";
            }
    }
    void rewind() { offsets.clear(); }             // replay from the beginning
};

int main() {
    Topic orders(3);
    for (auto [k, v] : vector<pair<string, string>>{{"order-1", "PLACED"}, {"order-2", "PLACED"}, {"order-1", "PAID"},
                                                    {"order-3", "PLACED"}, {"order-1", "SHIPPED"}, {"order-2", "CANCELLED"}})
        cout << "produce " << k << " " << v << " -> P" << orders.produce({k, v}) << "\n";

    ConsumerGroup email("email-svc"), analytics("analytics");
    cout << "email-svc (2 consumers):\n";   email.poll(orders, 2);
    cout << "analytics (1 consumer, independent offsets):\n"; analytics.poll(orders, 1);

    orders.produce({"order-3", "PAID"});
    cout << "email-svc polls again (only new messages):\n"; email.poll(orders, 2);
}
