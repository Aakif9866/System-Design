#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

enum class Extra { None, Wide, NoBall };
struct Ball { int runs; Extra extra = Extra::None; bool wicket = false; string comment{}; };

class Innings {
public:
    string team;
    vector<Ball> balls;
    int runs = 0, wickets = 0, legalBalls = 0;
    explicit Innings(string t) : team(std::move(t)) {}
    void add(const Ball& b) {
        balls.push_back(b);
        runs += b.runs + (b.extra != Extra::None ? 1 : 0);   // wide / no-ball: +1 extra run
        if (b.extra == Extra::None) legalBalls++;            // extras don't count as legal deliveries
        if (b.wicket) wickets++;
    }
    string overs() const { return to_string(legalBalls / 6) + "." + to_string(legalBalls % 6); }
    double runRate() const { return legalBalls ? runs * 6.0 / legalBalls : 0; }
};

class Observer { public: virtual void onBall(const Innings& inn, const Ball& b) = 0; virtual ~Observer() = default; };
class Scoreboard : public Observer {
public:
    void onBall(const Innings& i, const Ball&) override {
        cout << "  " << i.team << " " << i.runs << "/" << i.wickets << " (" << i.overs() << " ov, RR " << fixed << setprecision(2) << i.runRate() << ")\n";
    }
};
class Commentary : public Observer {
public:
    void onBall(const Innings& i, const Ball& b) override { if (!b.comment.empty()) cout << "    " << i.overs() << "  " << b.comment << "\n"; }
};

class Match {
    Innings current;
    vector<Observer*> observers;
    int maxOvers;
public:
    Match(const string& batting, int overs) : current(batting), maxOvers(overs) {}
    void subscribe(Observer* o) { observers.push_back(o); }
    void record(const Ball& b) {
        if (current.legalBalls >= maxOvers * 6 || current.wickets == 10) { cout << "  innings over\n"; return; }
        current.add(b);
        for (auto* o : observers) o->onBall(current, b);
    }
};

int main() {
    Match m("IND", 20);
    Scoreboard board; Commentary comm;
    m.subscribe(&board); m.subscribe(&comm);
    m.record({4, Extra::None, false, "Rohit drives through covers, FOUR!"});
    m.record({0, Extra::Wide, false, "Wide down leg"});
    m.record({1});
    m.record({6, Extra::None, false, "Kohli launches it over long-on, SIX!"});
    m.record({0, Extra::None, true, "Bowled him! Kohli departs"});
    m.record({0, Extra::NoBall, false, "No-ball, free hit coming"});
    m.record({2});
    m.record({1});
}
