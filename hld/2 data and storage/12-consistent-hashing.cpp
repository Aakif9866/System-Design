#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
using namespace std;

class ConsistentHashRing {
    map<size_t, string> ring;            // position on ring -> physical server
    int vnodes;
    static size_t h(const string& s) { return hash<string>{}(s); }
public:
    explicit ConsistentHashRing(int virtualNodes) : vnodes(virtualNodes) {}

    void addServer(const string& s) { for (int i = 0; i < vnodes; i++) ring[h(s + "#" + to_string(i))] = s; }
    void removeServer(const string& s) { for (int i = 0; i < vnodes; i++) ring.erase(h(s + "#" + to_string(i))); }

    const string& getServer(const string& key) const {
        auto it = ring.lower_bound(h(key));      // first server clockwise
        if (it == ring.end()) it = ring.begin(); // wrap around
        return it->second;
    }
};

int main() {
    const int KEYS = 100000;

    // --- Naive modulo hashing ---
    int movedModulo = 0;
    for (int i = 0; i < KEYS; i++) {
        size_t hv = hash<string>{}("key" + to_string(i));
        if (hv % 4 != hv % 5) movedModulo++;
    }

    // --- Consistent hashing ---
    ConsistentHashRing ring(150);
    for (auto s : {"S1", "S2", "S3", "S4"}) ring.addServer(s);
    unordered_map<int, string> before;
    unordered_map<string, int> load;
    for (int i = 0; i < KEYS; i++) { before[i] = ring.getServer("key" + to_string(i)); load[before[i]]++; }

    ring.addServer("S5");
    int movedRing = 0;
    for (int i = 0; i < KEYS; i++) if (ring.getServer("key" + to_string(i)) != before[i]) movedRing++;

    cout << "Load with 4 servers (150 vnodes each):";
    for (auto& [s, n] : load) cout << " " << s << "=" << n;
    cout << "\nAdding a 5th server moves:\n";
    cout << "  modulo hashing:     " << 100.0 * movedModulo / KEYS << "% of keys\n";
    cout << "  consistent hashing: " << 100.0 * movedRing / KEYS << "% of keys (ideal = 20%)\n";
}
