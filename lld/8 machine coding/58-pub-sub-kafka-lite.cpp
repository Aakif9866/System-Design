#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;

struct Message { string key, value; };

class Topic {
public:
    vector<vector<Message>> partitions;
    explicit Topic(int n) : partitions(n) {}
};

class Broker {
    map<string, Topic> topics;
    map<string, vector<string>> groupMembers;                     // "topic/group" -> consumers
    map<string, map<int, size_t>> offsets;                        // "topic/group" -> partition -> offset
    static string key(const string& t, const string& g) { return t + "/" + g; }
public:
    void createTopic(const string& name, int partitions) { topics.emplace(name, Topic(partitions)); }
    void publish(const string& t, const string& k, const string& v) {
        auto& parts = topics.at(t).partitions;
        size_t p = hash<string>{}(k) % parts.size();
        parts[p].push_back({k, v});
    }
    void subscribe(const string& t, const string& group, const string& consumer) {
        groupMembers[key(t, group)].push_back(consumer);
        cout << "  " << consumer << " joined " << group << " -> rebalance\n";
    }
    vector<int> assigned(const string& t, const string& group, const string& consumer) {
        auto& members = groupMembers[key(t, group)];
        vector<int> out;
        for (size_t p = 0; p < topics.at(t).partitions.size(); p++)
            if (members[p % members.size()] == consumer) out.push_back(static_cast<int>(p));
        return out;
    }
    void poll(const string& t, const string& group, const string& consumer) {
        for (int p : assigned(t, group, consumer)) {
            auto& log = topics.at(t).partitions[p];
            size_t& off = offsets[key(t, group)][p];
            for (; off < log.size(); off++)                         // process, then commit (at-least-once)
                cout << "    [" << group << "/" << consumer << "] P" << p << "@" << off << " " << log[off].key << "=" << log[off].value << "\n";
        }
    }
};

int main() {
    Broker b;
    b.createTopic("orders", 3);
    for (auto [k, v] : vector<pair<string, string>>{{"u1", "placed"}, {"u2", "placed"}, {"u1", "paid"}, {"u3", "placed"}, {"u1", "shipped"}})
        b.publish("orders", k, v);

    b.subscribe("orders", "email", "e1");
    b.subscribe("orders", "email", "e2");
    b.subscribe("orders", "analytics", "a1");
    cout << "poll:\n";
    b.poll("orders", "email", "e1");
    b.poll("orders", "email", "e2");
    b.poll("orders", "analytics", "a1");                         // independent offsets: reads everything
    b.publish("orders", "u2", "delivered");
    cout << "poll again (only new):\n";
    b.poll("orders", "email", "e1"); b.poll("orders", "email", "e2");
}
