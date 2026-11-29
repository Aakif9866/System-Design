// Trie where each node keeps its top-3 completions by count.
#include <algorithm>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class Trie {
    struct Node { map<char, unique_ptr<Node>> kids; vector<pair<int, string>> top; };
    Node root;
    const size_t K = 3;
    void remember(Node& n, int count, const string& q) {
        auto it = find_if(n.top.begin(), n.top.end(), [&](auto& p) { return p.second == q; });
        if (it != n.top.end()) it->first = count; else n.top.push_back({count, q});
        sort(n.top.rbegin(), n.top.rend());
        if (n.top.size() > K) n.top.resize(K);
    }
public:
    void insert(const string& q, int count) {      // built offline from aggregated search logs
        Node* n = &root;
        remember(*n, count, q);
        for (char c : q) {
            auto& next = n->kids[c];
            if (!next) next = make_unique<Node>();
            n = next.get();
            remember(*n, count, q);
        }
    }
    vector<string> suggest(const string& prefix) const {   // O(prefix length) at request time
        const Node* n = &root;
        for (char c : prefix) { auto it = n->kids.find(c); if (it == n->kids.end()) return {}; n = it->second.get(); }
        vector<string> out;
        for (auto& [cnt, q] : n->top) out.push_back(q);
        return out;
    }
};

int main() {
    Trie t;
    map<string, int> logCounts = {{"system design", 9800}, {"system design interview", 7200}, {"systemd", 1500},
                                  {"sys admin", 2100}, {"syntax error", 4000}, {"synonym", 3000}, {"system of a down", 2600}};
    for (auto& [q, c] : logCounts) t.insert(q, c);
    for (string p : {"s", "sy", "sys", "syn", "systemd", "xyz"}) {
        cout << "'" << p << "' ->";
        for (auto& s : t.suggest(p)) cout << " [" << s << "]";
        cout << "\n";
    }
}
