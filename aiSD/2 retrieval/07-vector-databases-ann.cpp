// Brute-force top-k vector search with a min-heap: the exact baseline every ANN index approximates.
#include <cmath>
#include <iostream>
#include <queue>
#include <random>
#include <vector>
using namespace std;

using Vec = vector<float>;
void normalize(Vec& v) { float n = 0; for (float x : v) n += x * x; n = sqrt(n); for (float& x : v) x /= n; }
float dot(const Vec& a, const Vec& b) { float s = 0; for (size_t i = 0; i < a.size(); i++) s += a[i] * b[i]; return s; }

vector<pair<float, int>> topK(const vector<Vec>& db, const Vec& q, size_t k) {
    priority_queue<pair<float, int>, vector<pair<float, int>>, greater<>> heap;   // min-heap of the best k
    for (int i = 0; i < static_cast<int>(db.size()); i++) {
        float s = dot(db[i], q);                       // vectors are normalised: dot = cosine
        if (heap.size() < k) heap.push({s, i});
        else if (s > heap.top().first) { heap.pop(); heap.push({s, i}); }
    }
    vector<pair<float, int>> out;
    while (!heap.empty()) { out.push_back(heap.top()); heap.pop(); }
    return {out.rbegin(), out.rend()};
}

int main() {
    const int N = 200000, D = 128;
    mt19937 rng(1);
    normal_distribution<float> g;
    vector<Vec> db(N, Vec(D));
    for (auto& v : db) { for (auto& x : v) x = g(rng); normalize(v); }

    Vec q = db[4242];                                  // query close to item 4242
    for (auto& x : q) x += 0.05f * g(rng);
    normalize(q);

    for (auto [score, id] : topK(db, q, 5)) cout << "  id " << id << "  cosine " << score << "\n";
    cout << "scanned " << N << " x " << D << " dims; ANN indexes (HNSW/IVF) avoid this full scan\n";
}
