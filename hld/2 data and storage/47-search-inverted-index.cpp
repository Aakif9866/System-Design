// Tiny inverted index with BM25 ranking.
#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

vector<string> tokenize(const string& text) {
    static const set<string> stop = {"the", "a", "and", "of", "to", "in", "is"};
    vector<string> out; string w; stringstream ss(text);
    while (ss >> w) {
        string t; for (char c : w) if (isalnum(static_cast<unsigned char>(c))) t += static_cast<char>(tolower(c));
        if (t.size() > 3 && t.back() == 's') t.pop_back();          // crude stemming: partitions -> partition
        if (!t.empty() && !stop.count(t)) out.push_back(t);
    }
    return out;
}

class SearchIndex {
    vector<string> docs;
    vector<size_t> lengths;
    map<string, map<int, int>> postings;                           // term -> doc -> frequency
public:
    void add(const string& text) {
        int id = static_cast<int>(docs.size());
        auto toks = tokenize(text);
        docs.push_back(text); lengths.push_back(toks.size());
        for (auto& t : toks) postings[t][id]++;
    }
    vector<pair<double, int>> search(const string& query, size_t k = 3) {
        const double k1 = 1.2, b = 0.75;
        double avgLen = 0; for (auto l : lengths) avgLen += l; avgLen /= lengths.size();
        map<int, double> score;
        for (auto& term : tokenize(query)) {
            auto it = postings.find(term);
            if (it == postings.end()) continue;
            double idf = log(1 + (docs.size() - it->second.size() + 0.5) / (it->second.size() + 0.5));
            for (auto [doc, tf] : it->second)
                score[doc] += idf * tf * (k1 + 1) / (tf + k1 * (1 - b + b * lengths[doc] / avgLen));
        }
        vector<pair<double, int>> ranked;
        for (auto [d, s] : score) ranked.push_back({s, d});
        sort(ranked.rbegin(), ranked.rend());
        if (ranked.size() > k) ranked.resize(k);
        return ranked;
    }
    const string& doc(int i) const { return docs[i]; }
};

int main() {
    SearchIndex idx;
    idx.add("Kafka partitions keep the order of events per key");
    idx.add("Redis cache keeps hot keys in memory");
    idx.add("Consistent hashing places keys on a ring of servers");
    idx.add("Kafka consumer groups share partitions between consumers");
    for (string q : {"kafka partitions", "cache keys", "ring servers"}) {
        cout << "query: " << q << "\n";
        for (auto [s, d] : idx.search(q)) cout << "  " << s << "  " << idx.doc(d) << "\n";
    }
}
