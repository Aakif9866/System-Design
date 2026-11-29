#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <vector>
using namespace std;

enum class VType { Bike = 0, Car = 1, Truck = 2 };
const char* name(VType t) { return t == VType::Bike ? "Bike" : t == VType::Car ? "Car" : "Truck"; }

struct Vehicle { string plate; VType type; };
struct Spot { string id; VType type; const Vehicle* parked = nullptr; };
struct Ticket { int id; Vehicle vehicle; Spot* spot; int entryHour; };

bool canFit(VType spot, VType vehicle) { return static_cast<int>(spot) >= static_cast<int>(vehicle); }

class FeeStrategy { public: virtual int fee(VType t, int hours) const = 0; virtual ~FeeStrategy() = default; };
class HourlyFee : public FeeStrategy {
public:
    int fee(VType t, int hours) const override { int rate[] = {10, 30, 60}; return max(1, hours) * rate[static_cast<int>(t)]; }
};
class FlatWeekendFee : public FeeStrategy {
public:
    int fee(VType t, int) const override { int flat[] = {50, 150, 300}; return flat[static_cast<int>(t)]; }
};

class DisplayBoard {     // observer
public:
    void update(const vector<vector<Spot>>& floors) {
        cout << "    [board]";
        for (size_t f = 0; f < floors.size(); f++) {
            int free = 0; for (auto& s : floors[f]) free += !s.parked;
            cout << " F" << f << ":" << free << " free";
        }
        cout << "\n";
    }
};

class ParkingLot {
    vector<vector<Spot>> floors;
    map<int, Ticket> active;
    unique_ptr<FeeStrategy> feeStrategy = make_unique<HourlyFee>();
    DisplayBoard* board = nullptr;
    mutex m;
    int nextTicket = 1;
public:
    ParkingLot(int floorCount, const vector<VType>& layout) {
        for (int f = 0; f < floorCount; f++) {
            vector<Spot> spots;
            for (size_t i = 0; i < layout.size(); i++) spots.push_back({"F" + to_string(f) + "-" + to_string(i), layout[i]});
            floors.push_back(spots);
        }
    }
    void setFee(unique_ptr<FeeStrategy> s) { feeStrategy = std::move(s); }
    void attach(DisplayBoard* b) { board = b; }

    optional<int> park(const Vehicle& v, int hour) {
        lock_guard<mutex> lock(m);                 // find + occupy must be atomic
        for (auto& floor : floors)                 // nearest-first: lowest floor, lowest index, smallest fitting spot first
            for (int size = static_cast<int>(v.type); size <= 2; size++)
                for (auto& s : floor)
                    if (!s.parked && static_cast<int>(s.type) == size && canFit(s.type, v.type)) {
                        int id = nextTicket++;
                        auto [it, _] = active.emplace(id, Ticket{id, v, &s, hour});
                        s.parked = &it->second.vehicle;
                        cout << "  " << name(v.type) << " " << v.plate << " -> spot " << s.id << " (ticket " << id << ")\n";
                        if (board) board->update(floors);
                        return id;
                    }
        cout << "  " << name(v.type) << " " << v.plate << " -> LOT FULL\n";
        return nullopt;
    }
    int unpark(int ticketId, int hour) {
        lock_guard<mutex> lock(m);
        auto it = active.find(ticketId);
        if (it == active.end()) { cout << "  invalid ticket\n"; return 0; }
        Ticket& t = it->second;
        int fee = feeStrategy->fee(t.vehicle.type, hour - t.entryHour);
        cout << "  " << t.vehicle.plate << " leaves " << t.spot->id << " after " << hour - t.entryHour << "h, pays Rs " << fee << "\n";
        t.spot->parked = nullptr;
        active.erase(it);
        if (board) board->update(floors);
        return fee;
    }
};

int main() {
    ParkingLot lot(2, {VType::Bike, VType::Car, VType::Car, VType::Truck});
    DisplayBoard board;
    lot.attach(&board);

    auto t1 = lot.park({"KA-01-1111", VType::Car}, 9);
    auto t2 = lot.park({"KA-02-2222", VType::Bike}, 9);
    lot.park({"KA-03-3333", VType::Truck}, 10);
    lot.park({"KA-04-4444", VType::Bike}, 10);    // bike spot taken -> uses a car spot
    lot.unpark(*t1, 12);
    lot.setFee(make_unique<FlatWeekendFee>());     // swap pricing at run time
    lot.unpark(*t2, 18);
}
