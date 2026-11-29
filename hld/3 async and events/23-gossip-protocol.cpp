// Simulates push-pull gossip spreading a heartbeat update through a cluster.
#include <cmath>
#include <iostream>
#include <random>
#include <vector>
using namespace std;

int main() {
    const int N = 1000, FANOUT = 3;
    mt19937 rng(7);
    uniform_int_distribution<int> pick(0, N - 1);

    // version[i] = the version of "node 0's status" that node i knows. Node 0 publishes version 1.
    vector<int> version(N, 0);
    version[0] = 1;

    for (int round = 1; round <= 30; round++) {
        vector<int> next = version;
        for (int node = 0; node < N; node++)
            for (int f = 0; f < FANOUT; f++) {
                int peer = pick(rng);
                int newest = max(version[node], version[peer]);   // push-pull: both keep the higher version
                next[node] = max(next[node], newest);
                next[peer] = max(next[peer], newest);
            }
        version = next;
        int informed = 0;
        for (int v : version) informed += (v == 1);
        cout << "round " << round << ": " << informed << "/" << N << " nodes know\n";
        if (informed == N) {
            cout << "Converged in " << round << " rounds (log3(1000) ~ " << log(N) / log(FANOUT) << ")\n";
            break;
        }
    }
}
