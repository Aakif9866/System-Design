#include <deque>
#include <iostream>
#include <map>
#include <memory>
#include <random>
#include <string>
using namespace std;

class DiceStrategy { public: virtual int roll() = 0; virtual ~DiceStrategy() = default; };
class NormalDice : public DiceStrategy {
    int count; mt19937 rng;
public:
    NormalDice(int c, unsigned seed) : count(c), rng(seed) {}
    int roll() override { int s = 0; for (int i = 0; i < count; i++) s += uniform_int_distribution<int>(1, 6)(rng); return s; }
};

class Board {
    int size;
    map<int, int> jumps;                       // snakes AND ladders: start -> end
public:
    explicit Board(int s) : size(s) {}
    void addJump(int from, int to) {
        if (from == size || from <= 1) throw invalid_argument("invalid jump");
        jumps[from] = to;
    }
    int finalPosition(int pos) const {
        auto it = jumps.find(pos);
        while (it != jumps.end()) {
            cout << (it->second < pos ? "    snake! " : "    ladder! ") << pos << " -> " << it->second << "\n";
            pos = it->second; it = jumps.find(pos);
        }
        return pos;
    }
    int getSize() const { return size; }
};

struct Player { string name; int pos = 0; };

class Game {
    Board board;
    unique_ptr<DiceStrategy> dice;
    deque<Player> players;
public:
    Game(Board b, unique_ptr<DiceStrategy> d) : board(std::move(b)), dice(std::move(d)) {}
    void addPlayer(const string& n) { players.push_back({n}); }

    void play() {
        for (int turn = 1; turn <= 500; turn++) {      // safety cap
            Player p = players.front(); players.pop_front();
            int roll = dice->roll(), next = p.pos + roll;
            if (next > board.getSize()) { cout << p.name << " rolled " << roll << ", needs exact roll, stays at " << p.pos << "\n"; }
            else {
                cout << p.name << " rolled " << roll << ": " << p.pos << " -> " << next << "\n";
                p.pos = board.finalPosition(next);
                if (p.pos == board.getSize()) { cout << "*** " << p.name << " WINS in turn " << turn << " ***\n"; return; }
            }
            players.push_back(p);
        }
    }
};

int main() {
    Board b(30);                                 // small board so the demo is short
    b.addJump(3, 22); b.addJump(5, 8); b.addJump(11, 26); b.addJump(20, 29);   // ladders
    b.addJump(17, 4); b.addJump(19, 7); b.addJump(21, 9); b.addJump(27, 1);    // snakes

    Game g(std::move(b), make_unique<NormalDice>(1, 2024));
    g.addPlayer("Riya");
    g.addPlayer("Kabir");
    g.play();
}
