#include <cmath>
#include <functional>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class BloomFilter {
    vector<bool> bits;
    int k;
    // Double hashing: h_i(x) = h1(x) + i*h2(x)  (standard trick to get k hashes from 2)
    size_t index(const string& s, int i) const {
        size_t h1 = hash<string>{}(s), h2 = hash<string>{}(s + "#salt") | 1;
        return (h1 + i * h2) % bits.size();
    }
public:
    BloomFilter(size_t n, double p) {
        size_t m = (size_t)ceil(-(double)n * log(p) / (log(2) * log(2)));
        k = max(1, (int)round((double)m / n * log(2)));
        bits.assign(m, false);
        cout << "Bloom filter: " << m << " bits (" << m / 8 / 1024 << " KB), k = " << k << "\n";
    }
    void add(const string& s) { for (int i = 0; i < k; i++) bits[index(s, i)] = true; }
    bool mightContain(const string& s) const {
        for (int i = 0; i < k; i++) if (!bits[index(s, i)]) return false;   // definitely not
        return true;                                                         // probably yes
    }
};

int main() {
    const int N = 100000;
    BloomFilter takenUsernames(N, 0.01);
    for (int i = 0; i < N; i++) takenUsernames.add("user" + to_string(i));

    for (string name : {"user42", "aakif_dev", "user99999"})
        cout << "  '" << name << "' -> " << (takenUsernames.mightContain(name) ? "probably taken (check DB)" : "definitely free") << "\n";

    int falsePositives = 0, trials = 100000;
    for (int i = 0; i < trials; i++) if (takenUsernames.mightContain("fresh" + to_string(i))) falsePositives++;
    cout << "False-positive rate on " << trials << " unseen names: " << 100.0 * falsePositives / trials << "% (target 1%)\n";
}
