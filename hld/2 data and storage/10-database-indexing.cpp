// Full table scan vs a sorted secondary index (the core idea behind B+ trees).
#include <algorithm>
#include <chrono>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Row { int id; string email; int age; };

int main() {
    const int N = 2'000'000;
    vector<Row> table;                                   // "heap" table: rows in insert order
    table.reserve(N);
    for (int i = 0; i < N; i++) table.push_back({i, "user" + to_string((i * 7919) % N) + "@mail.com", 18 + i % 50});

    // Build a secondary index on email: sorted (key, row position)
    vector<pair<string, int>> emailIndex;
    emailIndex.reserve(N);
    for (int i = 0; i < N; i++) emailIndex.push_back({table[i].email, i});
    sort(emailIndex.begin(), emailIndex.end());

    string target = "user1234567@mail.com";

    auto t1 = chrono::steady_clock::now();
    int found1 = -1, comparisons1 = 0;
    for (auto& r : table) { comparisons1++; if (r.email == target) { found1 = r.id; break; } }   // O(n)
    auto t2 = chrono::steady_clock::now();

    auto it = lower_bound(emailIndex.begin(), emailIndex.end(), make_pair(target, -1));  // O(log n)
    int found2 = (it != emailIndex.end() && it->first == target) ? table[it->second].id : -1;
    auto t3 = chrono::steady_clock::now();

    cout << "Full scan:   id " << found1 << ", " << comparisons1 << " comparisons, "
         << chrono::duration_cast<chrono::microseconds>(t2 - t1).count() << " us\n";
    cout << "Index seek:  id " << found2 << ", ~" << 21 << " comparisons (log2 of 2M), "
         << chrono::duration_cast<chrono::microseconds>(t3 - t2).count() << " us\n";
    cout << "Cost: the index is a second copy of every email and must be updated on every insert.\n";
}
