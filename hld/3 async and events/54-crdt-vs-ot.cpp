// G-Counter CRDT: replicas count independently, merge in any order, always converge.
#include <algorithm>
#include <iostream>
#include <map>
#include <string>
using namespace std;

class GCounter {
    string self;
    map<string, int> counts;                          // replica id -> increments seen from that replica
public:
    explicit GCounter(string id) : self(std::move(id)) {}
    void increment(int n = 1) { counts[self] += n; }
    void merge(const GCounter& other) {               // commutative, associative, idempotent
        for (auto& [id, c] : other.counts) counts[id] = max(counts[id], c);
    }
    int value() const { int s = 0; for (auto& [id, c] : counts) s += c; return s; }
};

int main() {
    // three replicas of a "likes" counter, each updated while offline
    GCounter mumbai("mumbai"), delhi("delhi"), chennai("chennai");
    mumbai.increment(3); delhi.increment(5); chennai.increment(2);

    GCounter a = mumbai, b = delhi;
    a.merge(delhi); a.merge(chennai);                 // order 1
    b.merge(chennai); b.merge(mumbai); b.merge(mumbai);   // order 2, with a duplicate merge
    cout << "replica A sees " << a.value() << ", replica B sees " << b.value() << " (converged, duplicates harmless)\n";

    delhi.increment();                                 // new like in Delhi
    a.merge(delhi); b.merge(delhi);
    cout << "after another like: A=" << a.value() << " B=" << b.value() << "\n";
}
