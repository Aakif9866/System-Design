// Snowflake ID generator: 41-bit timestamp | 10-bit machine | 12-bit sequence
#include <chrono>
#include <cstdint>
#include <iostream>
#include <mutex>
#include <set>
#include <stdexcept>
using namespace std;

class Snowflake {
    const uint64_t epoch = 1735689600000ULL;      // 2025-01-01 in ms (custom epoch)
    uint64_t machine, lastMs = 0, sequence = 0;
    mutex m;
    static uint64_t nowMs() { return chrono::duration_cast<chrono::milliseconds>(chrono::system_clock::now().time_since_epoch()).count(); }
public:
    explicit Snowflake(uint64_t machineId) : machine(machineId) { if (machineId >= 1024) throw invalid_argument("machine id must fit 10 bits"); }
    uint64_t next() {
        lock_guard<mutex> g(m);
        uint64_t ms = nowMs();
        if (ms < lastMs) throw runtime_error("clock moved backwards");      // never risk duplicates
        if (ms == lastMs) {
            sequence = (sequence + 1) & 0xFFF;                               // 12 bits
            if (sequence == 0) while ((ms = nowMs()) <= lastMs) {}           // 4096 used this ms: wait
        } else sequence = 0;
        lastMs = ms;
        return ((ms - epoch) << 22) | (machine << 12) | sequence;
    }
    static void decode(uint64_t id) {
        cout << "  id " << id << " -> ms+" << (id >> 22) << " machine " << ((id >> 12) & 0x3FF) << " seq " << (id & 0xFFF) << "\n";
    }
};

int main() {
    Snowflake a(1), b(2);
    set<uint64_t> seen;
    uint64_t prev = 0; bool sorted = true;
    for (int i = 0; i < 200000; i++) {
        uint64_t id = (i % 2 ? a : b).next();
        seen.insert(id);
        if (i % 2 && id < prev) sorted = false;     // per generator, IDs only grow
        if (i % 2) prev = id;
    }
    cout << "generated 200000 ids, unique: " << seen.size() << ", per-machine increasing: " << boolalpha << sorted << "\n";
    Snowflake::decode(a.next());
    Snowflake::decode(b.next());
}
