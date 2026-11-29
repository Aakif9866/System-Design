#include <climits>
#include <cstdlib>
#include <iostream>
#include <set>
#include <string>
#include <vector>
using namespace std;

enum class Dir { Up, Down, Idle };

class Elevator {
public:
    int id, floor = 0;
    Dir dir = Dir::Idle;
    set<int> stops;
    explicit Elevator(int i) : id(i) {}

    void addStop(int f) { if (f != floor) stops.insert(f); }
    void step() {                                     // LOOK: continue in current direction while stops remain ahead
        if (stops.empty()) { dir = Dir::Idle; return; }
        bool above = stops.upper_bound(floor) != stops.end();
        bool below = stops.lower_bound(floor) != stops.begin();
        if (dir == Dir::Idle || (dir == Dir::Up && !above) || (dir == Dir::Down && !below)) dir = above ? Dir::Up : Dir::Down;
        floor += (dir == Dir::Up) ? 1 : -1;
        if (stops.erase(floor)) cout << "    E" << id << " stops at floor " << floor << " (doors open)\n";
    }
};

class DispatchStrategy {
public:
    virtual Elevator* pick(vector<Elevator>& cars, int floor, Dir want) = 0;
    virtual ~DispatchStrategy() = default;
};
class NearestSuitable : public DispatchStrategy {
public:
    Elevator* pick(vector<Elevator>& cars, int floor, Dir want) override {
        Elevator* best = nullptr; int bestCost = INT_MAX;
        for (auto& e : cars) {
            int cost = abs(e.floor - floor);
            bool onTheWay = (e.dir == Dir::Up && want == Dir::Up && e.floor <= floor) || (e.dir == Dir::Down && want == Dir::Down && e.floor >= floor);
            if (e.dir != Dir::Idle && !onTheWay) cost += 10 + static_cast<int>(e.stops.size());   // busy elsewhere
            if (cost < bestCost) { bestCost = cost; best = &e; }
        }
        return best;
    }
};

class Controller {
    vector<Elevator> cars;
    NearestSuitable dispatcher;
public:
    explicit Controller(int n) { for (int i = 0; i < n; i++) cars.emplace_back(i); }
    void hallCall(int floor, Dir d) {
        Elevator* e = dispatcher.pick(cars, floor, d);
        cout << "  hall call at " << floor << (d == Dir::Up ? " (up)" : " (down)") << " -> E" << e->id << " (at floor " << e->floor << ")\n";
        e->addStop(floor);
    }
    void cabinCall(int car, int floor) { cout << "  inside E" << car << ": press " << floor << "\n"; cars[car].addStop(floor); }
    void tick(int t) {
        cout << " t=" << t << ":";
        for (auto& e : cars) cout << " E" << e.id << "@" << e.floor;
        cout << "\n";
        for (auto& e : cars) e.step();
    }
};

int main() {
    Controller c(2);
    c.hallCall(5, Dir::Down);
    c.cabinCall(0, 3);
    c.hallCall(1, Dir::Up);
    for (int t = 0; t < 7; t++) {
        if (t == 2) c.cabinCall(1, 8);
        c.tick(t);
    }
}
