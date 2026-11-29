#include <cmath>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace std;

struct Location { double x, y; };
double dist(Location a, Location b) { return hypot(a.x - b.x, a.y - b.y); }

struct Driver { string name; Location loc; bool available = true; double rating; };
enum class RideStatus { Requested, Accepted, InProgress, Completed, Cancelled };
const char* str(RideStatus s) { const char* n[] = {"REQUESTED", "ACCEPTED", "IN_PROGRESS", "COMPLETED", "CANCELLED"}; return n[static_cast<int>(s)]; }

class MatchingStrategy { public: virtual Driver* match(vector<Driver>& ds, Location from) = 0; virtual ~MatchingStrategy() = default; };
class NearestDriver : public MatchingStrategy {
public:
    Driver* match(vector<Driver>& ds, Location from) override {
        Driver* best = nullptr;
        for (auto& d : ds) if (d.available && dist(d.loc, from) <= 5 && (!best || dist(d.loc, from) < dist(best->loc, from))) best = &d;
        return best;
    }
};

class Pricing { public: virtual double fare(double km) const = 0; virtual ~Pricing() = default; };
class StandardPricing : public Pricing { public: double fare(double km) const override { return 50 + 12 * km; } };
class SurgePricing : public Pricing {               // decorator over any pricing
    unique_ptr<Pricing> base; double multiplier;
public:
    SurgePricing(unique_ptr<Pricing> b, double m) : base(std::move(b)), multiplier(m) {}
    double fare(double km) const override { return base->fare(km) * multiplier; }
};

class Ride {
    RideStatus status = RideStatus::Requested;
    bool move(RideStatus from, RideStatus to) {
        if (status != from) { cout << "    invalid: " << str(status) << " -> " << str(to) << "\n"; return false; }
        status = to; cout << "    ride " << id << ": " << str(to) << "\n"; return true;
    }
public:
    int id; string rider; Driver* driver; Location from, to;
    Ride(int i, string r, Driver* d, Location f, Location t) : id(i), rider(std::move(r)), driver(d), from(f), to(t) {}
    bool accept() { return move(RideStatus::Requested, RideStatus::Accepted); }
    bool start() { return move(RideStatus::Accepted, RideStatus::InProgress); }
    bool complete(const Pricing& p) {
        if (!move(RideStatus::InProgress, RideStatus::Completed)) return false;
        cout << "    fare for " << dist(from, to) << " km: Rs " << p.fare(dist(from, to)) << "\n";
        driver->loc = to; driver->available = true;
        return true;
    }
};

class RideService {
    vector<Driver> drivers;
    NearestDriver matcher;
    int nextId = 1;
public:
    void online(const Driver& d) { drivers.push_back(d); }
    optional<Ride> request(const string& rider, Location from, Location to) {
        Driver* d = matcher.match(drivers, from);
        if (!d) { cout << "  " << rider << ": no drivers nearby\n"; return nullopt; }
        d->available = false;                        // claim the driver (atomic in a real system)
        cout << "  " << rider << " matched with " << d->name << " (" << dist(d->loc, from) << " km away)\n";
        return Ride(nextId++, rider, d, from, to);
    }
};

int main() {
    RideService svc;
    svc.online({"Ramesh", {1, 1}, true, 4.8});
    svc.online({"Suresh", {4, 4}, true, 4.6});

    auto r1 = svc.request("Riya", {0, 0}, {6, 8});
    auto r2 = svc.request("Kabir", {0, 1}, {3, 4});   // Ramesh is busy -> Suresh
    auto r3 = svc.request("Meera", {0, 0}, {1, 1});   // nobody left

    StandardPricing normal;
    r1->accept(); r1->start(); r1->complete(normal);
    SurgePricing surge(make_unique<StandardPricing>(), 1.5);
    r2->complete(surge);                               // invalid: not started yet
    r2->accept(); r2->start(); r2->complete(surge);
    (void)r3;
}
