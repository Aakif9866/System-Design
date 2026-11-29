#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>
using namespace std;

struct Preference { set<string> genders; int minAge, maxAge; double maxKm; };
struct User {
    int id; string name, gender; int age; double x, y;
    set<string> interests; Preference pref;
};

double distanceKm(const User& a, const User& b) { return hypot(a.x - b.x, a.y - b.y); }

// ---------- Strategy: how to score a pair ----------
class Matcher { public: virtual double score(const User& a, const User& b) const = 0; virtual ~Matcher() = default; };
class InterestsMatcher : public Matcher {
public:
    double score(const User& a, const User& b) const override {
        int shared = 0;
        for (auto& i : a.interests) shared += b.interests.count(i);
        size_t total = max(a.interests.size(), b.interests.size());
        return total ? double(shared) / total : 0;
    }
};
class HybridMatcher : public Matcher {
    InterestsMatcher interests;
public:
    double score(const User& a, const User& b) const override {
        double dist = 1 - min(1.0, distanceKm(a, b) / a.pref.maxKm);
        return 0.6 * interests.score(a, b) + 0.4 * dist;
    }
};

class DatingApp {
    map<int, User> users;
    set<pair<int, int>> rightSwipes, seen;
    vector<pair<int, int>> matches;
    unique_ptr<Matcher> matcher = make_unique<HybridMatcher>();

    static bool accepts(const User& a, const User& b) {           // does a's preference accept b?
        return a.pref.genders.count(b.gender) && b.age >= a.pref.minAge && b.age <= a.pref.maxAge && distanceKm(a, b) <= a.pref.maxKm;
    }
public:
    void add(const User& u) { users[u.id] = u; }

    vector<pair<double, int>> recommend(int uid) {
        const User& me = users[uid];
        vector<pair<double, int>> out;
        for (auto& [id, other] : users) {
            if (id == uid || seen.count({uid, id})) continue;
            if (!accepts(me, other) || !accepts(other, me)) continue;  // mutual filter
            out.push_back({matcher->score(me, other), id});
        }
        sort(out.rbegin(), out.rend());
        return out;
    }

    void swipe(int from, int to, bool right) {
        seen.insert({from, to});
        cout << users[from].name << (right ? " likes " : " passes ") << users[to].name << "\n";
        if (!right) return;
        rightSwipes.insert({from, to});
        if (rightSwipes.count({to, from})) {
            matches.push_back({from, to});
            cout << "  IT'S A MATCH! Notifying " << users[from].name << " & " << users[to].name << ", chat room opened\n";
        }
    }
    const string& name(int id) { return users[id].name; }
};

int main() {
    DatingApp app;
    app.add({1, "Aarav", "M", 26, 0, 0, {"music", "travel", "cricket"}, {{"F"}, 22, 30, 10}});
    app.add({2, "Diya", "F", 25, 2, 1, {"music", "travel", "books"}, {{"M"}, 24, 32, 15}});
    app.add({3, "Isha", "F", 28, 6, 6, {"cricket"}, {{"M"}, 25, 35, 20}});
    app.add({4, "Meera", "F", 35, 1, 1, {"music"}, {{"M"}, 30, 40, 10}});   // outside Aarav's age range

    cout << "Recommendations for Aarav:\n";
    for (auto& [score, id] : app.recommend(1)) cout << "  " << app.name(id) << " (score " << score << ")\n";

    app.swipe(1, 2, true);
    app.swipe(1, 3, false);
    app.swipe(2, 1, true);   // mutual -> match
}
