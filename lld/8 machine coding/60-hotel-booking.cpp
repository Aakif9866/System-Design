#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

// Days are simple integers (day 0 = Monday) to keep the logic visible.
enum class RoomType { Standard, Deluxe };
struct Booking { int id; string guest; int in, out; bool active = true; };
struct Room { int number; RoomType type; int basePrice; vector<Booking> bookings; };

bool overlaps(int a1, int a2, int b1, int b2) { return a1 < b2 && b1 < a2; }   // half-open [in, out)

class PricingRule { public: virtual int apply(int price, int day, bool member) const = 0; virtual ~PricingRule() = default; };
class WeekendSurcharge : public PricingRule { public: int apply(int p, int day, bool) const override { return (day % 7 >= 5) ? p * 12 / 10 : p; } };
class MemberDiscount : public PricingRule { public: int apply(int p, int, bool member) const override { return member ? p * 9 / 10 : p; } };

class Hotel {
    vector<Room> rooms;
    vector<unique_ptr<PricingRule>> rules;
    int nextId = 1;
public:
    Hotel() {
        rooms = {{101, RoomType::Standard, 3000, {}}, {102, RoomType::Standard, 3000, {}}, {201, RoomType::Deluxe, 6000, {}}};
        rules.push_back(make_unique<WeekendSurcharge>());
        rules.push_back(make_unique<MemberDiscount>());
    }
    bool free(const Room& r, int in, int out) const {
        for (auto& b : r.bookings) if (b.active && overlaps(in, out, b.in, b.out)) return false;
        return true;
    }
    int price(const Room& r, int in, int out, bool member) const {
        int total = 0;
        for (int d = in; d < out; d++) { int p = r.basePrice; for (auto& rule : rules) p = rule->apply(p, d, member); total += p; }
        return total;
    }
    int book(const string& guest, RoomType type, int in, int out, bool member) {
        for (auto& r : rooms)                      // in a real system: lock the room / DB transaction
            if (r.type == type && free(r, in, out)) {
                int id = nextId++;
                r.bookings.push_back({id, guest, in, out});
                cout << "  " << guest << " -> room " << r.number << " nights " << in << "-" << out << ", Rs " << price(r, in, out, member) << " (booking " << id << ")\n";
                return id;
            }
        cout << "  " << guest << ": no room available for days " << in << "-" << out << "\n";
        return -1;
    }
    void cancel(int id) {
        for (auto& r : rooms) for (auto& b : r.bookings) if (b.id == id && b.active) { b.active = false; cout << "  booking " << id << " cancelled\n"; }
    }
};

int main() {
    Hotel h;
    h.book("Riya", RoomType::Deluxe, 4, 7, false);   // Fri..Sun nights include weekend surcharge
    int k = h.book("Kabir", RoomType::Deluxe, 5, 6, true);   // overlaps -> unavailable
    h.book("Meera", RoomType::Deluxe, 7, 9, true);   // back-to-back with Riya is fine
    h.cancel(k);                                      // nothing to cancel (was -1)
    int a = h.book("Aman", RoomType::Standard, 1, 3, false);
    h.book("Zoya", RoomType::Standard, 2, 4, false);  // gets room 102
    h.book("Dev", RoomType::Standard, 2, 3, false);   // both standard rooms busy
    h.cancel(a);
    h.book("Dev", RoomType::Standard, 2, 3, false);   // now room 101 is free
}
