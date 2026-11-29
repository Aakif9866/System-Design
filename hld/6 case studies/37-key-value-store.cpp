// Dynamo-style KV store: consistent-hash ring, N replicas, quorum W/R, versioned values, read repair.
#include <functional>
#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <vector>
using namespace std;

struct Versioned { string value; int version; };

struct Node {
    string name; bool up = true;
    map<string, Versioned> data{};
};

class KVStore {
    map<size_t, Node*> ring;
    int N, W, R;
public:
    KVStore(vector<Node>& nodes, int n, int w, int r) : N(n), W(w), R(r) {
        for (auto& nd : nodes) for (int v = 0; v < 50; v++) ring[hash<string>{}(nd.name + "#" + to_string(v))] = &nd;
    }
    vector<Node*> preferenceList(const string& key) {          // next N distinct nodes clockwise
        vector<Node*> out;
        auto it = ring.lower_bound(hash<string>{}(key));
        while ((int)out.size() < N) {
            if (it == ring.end()) it = ring.begin();
            bool seen = false;
            for (auto* n : out) seen |= (n == it->second);
            if (!seen) out.push_back(it->second);
            ++it;
        }
        return out;
    }
    bool put(const string& key, const string& value) {
        auto replicas = preferenceList(key);
        int newVersion = 1;
        for (auto* n : replicas) if (n->up && n->data.count(key)) newVersion = max(newVersion, n->data[key].version + 1);
        int acks = 0;
        for (auto* n : replicas) if (n->up) { n->data[key] = {value, newVersion}; acks++; }
        cout << "  put " << key << "=" << value << " v" << newVersion << ": " << acks << "/" << N << " acks -> " << (acks >= W ? "OK" : "FAIL (W not met)") << "\n";
        return acks >= W;
    }
    optional<string> get(const string& key) {
        auto replicas = preferenceList(key);
        vector<Node*> responded;
        optional<Versioned> best;
        for (auto* n : replicas) {
            if (!n->up) continue;
            responded.push_back(n);
            if (n->data.count(key) && (!best || n->data[key].version > best->version)) best = n->data[key];
            if ((int)responded.size() == R) break;
        }
        if ((int)responded.size() < R || !best) return nullopt;
        for (auto* n : responded)                               // read repair
            if (!n->data.count(key) || n->data[key].version < best->version) {
                cout << "  read-repair: updating stale " << n->name << "\n";
                n->data[key] = *best;
            }
        return best->value + " (v" + to_string(best->version) + ")";
    }
};

int main() {
    vector<Node> nodes = {{"A"}, {"B"}, {"C"}, {"D"}, {"E"}};
    KVStore kv(nodes, 3, 2, 2);                                  // N=3, W=2, R=2 -> R+W>N

    auto pl = kv.preferenceList("cart:riya");
    cout << "cart:riya lives on: " << pl[0]->name << ", " << pl[1]->name << ", " << pl[2]->name << "\n";

    kv.put("cart:riya", "[phone]");
    pl[2]->up = false;                                           // one replica goes down
    kv.put("cart:riya", "[phone, case]");                        // still succeeds with W=2
    pl[2]->up = true;                                            // comes back with stale v1
    pl[0]->up = false;                                           // another node down during the read
    string r1 = kv.get("cart:riya").value_or("unavailable");
    cout << "  get -> " << r1 << "\n";
    pl[1]->up = false;
    string r2 = kv.get("cart:riya").value_or("unavailable (R not met)");
    cout << "  get with 2 of 3 replicas down -> " << r2 << "\n";
}
