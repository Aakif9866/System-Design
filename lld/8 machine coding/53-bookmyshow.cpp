#include <iostream>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <vector>
using namespace std;

enum class SeatStatus { Free, Held, Booked };
struct ShowSeat { string id; int price; SeatStatus status = SeatStatus::Free; string holder{}; int holdUntil = 0; };

class Show {
public:
    string movie, time;
    map<string, ShowSeat> seats;
    mutex m;                                       // one lock per show
    Show(string mv, string t) : movie(std::move(mv)), time(std::move(t)) {
        for (char row : string("AB")) for (int n = 1; n <= 4; n++) {
            string id = string(1, row) + to_string(n);
            seats[id] = {id, row == 'A' ? 200 : 350};
        }
    }
};

struct Booking { int id; string user; Show* show; vector<string> seats; int amount; bool confirmed = false; };

class BookingService {
    map<int, Booking> bookings;
    int nextId = 1;
    void expireHolds(Show& s, int now) {
        for (auto& [id, seat] : s.seats)
            if (seat.status == SeatStatus::Held && seat.holdUntil <= now) { seat.status = SeatStatus::Free; seat.holder.clear(); }
    }
public:
    optional<int> hold(Show& s, const string& user, const vector<string>& ids, int now) {
        lock_guard<mutex> lock(s.m);
        expireHolds(s, now);
        for (auto& id : ids)                       // all-or-nothing check
            if (s.seats.at(id).status != SeatStatus::Free) { cout << "  " << user << ": seat " << id << " unavailable\n"; return nullopt; }
        int amount = 0;
        for (auto& id : ids) { auto& seat = s.seats.at(id); seat.status = SeatStatus::Held; seat.holder = user; seat.holdUntil = now + 5; amount += seat.price; }
        int bid = nextId++;
        bookings[bid] = {bid, user, &s, ids, amount};
        cout << "  " << user << " holds " << ids.size() << " seats for Rs " << amount << " (booking " << bid << ", expires in 5 min)\n";
        return bid;
    }
    bool confirm(int bid, int now) {
        Booking& b = bookings.at(bid);
        lock_guard<mutex> lock(b.show->m);
        expireHolds(*b.show, now);
        for (auto& id : b.seats) {
            auto& seat = b.show->seats.at(id);
            if (seat.status != SeatStatus::Held || seat.holder != b.user) { cout << "  booking " << bid << ": hold expired, payment refunded\n"; return false; }
        }
        for (auto& id : b.seats) b.show->seats.at(id).status = SeatStatus::Booked;
        b.confirmed = true;
        cout << "  booking " << bid << " CONFIRMED for " << b.user << "\n";
        return true;
    }
    void printMap(Show& s) {
        lock_guard<mutex> lock(s.m);
        cout << "  " << s.movie << " " << s.time << ": ";
        for (auto& [id, seat] : s.seats) cout << id << (seat.status == SeatStatus::Free ? "." : seat.status == SeatStatus::Held ? "h" : "X") << " ";
        cout << "\n";
    }
};

int main() {
    Show show("Kalki 2898 AD", "7:30pm");
    BookingService svc;
    auto riya = svc.hold(show, "riya", {"A1", "A2"}, 0);
    svc.hold(show, "kabir", {"A2", "A3"}, 1);        // A2 already held -> rejected entirely
    auto kabir = svc.hold(show, "kabir", {"B1"}, 1);
    svc.printMap(show);
    svc.confirm(*riya, 3);                           // paid in time
    svc.confirm(*kabir, 9);                          // too late: hold expired at t=6
    svc.printMap(show);
}
