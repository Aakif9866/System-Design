#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;

struct Player { string name; char symbol; };

class Board {
    int n;
    vector<vector<char>> grid;
public:
    explicit Board(int size) : n(size), grid(size, vector<char>(size, '.')) {}
    bool place(int r, int c, char s) {
        if (r < 0 || c < 0 || r >= n || c >= n || grid[r][c] != '.') return false;
        grid[r][c] = s; return true;
    }
    int size() const { return n; }
    void print() const { for (auto& row : grid) { cout << "  "; for (char ch : row) cout << ch << ' '; cout << "\n"; } }
};

class Scoreboard {                              // observer
    map<string, int> wins;
public:
    void onGameOver(const string& winner) { if (!winner.empty()) wins[winner]++; cout << "  [scoreboard] " << (winner.empty() ? "draw" : winner + " wins") << "\n"; }
};

class TicTacToeGame {
    Board board;
    deque<Player> turns;
    // O(1) win check: counters per row/col/diag, +1 for player 0, -1 for player 1
    vector<int> rows, cols; int diag = 0, anti = 0, moves = 0;
    Scoreboard& scoreboard;
    bool over = false;
public:
    TicTacToeGame(int n, Player a, Player b, Scoreboard& s)
        : board(n), turns{a, b}, rows(n, 0), cols(n, 0), scoreboard(s) {}

    void play(int r, int c) {
        if (over) { cout << "Game over already\n"; return; }
        Player p = turns.front();
        if (!board.place(r, c, p.symbol)) { cout << p.name << " -> (" << r << "," << c << ") invalid, try again\n"; return; }
        cout << p.name << " -> (" << r << "," << c << ")\n";
        int n = board.size(), v = (p.symbol == 'X') ? 1 : -1;
        rows[r] += v; cols[c] += v;
        if (r == c) diag += v;
        if (r + c == n - 1) anti += v;
        moves++;
        if (abs(rows[r]) == n || abs(cols[c]) == n || abs(diag) == n || abs(anti) == n) {
            board.print(); over = true; scoreboard.onGameOver(p.name); return;
        }
        if (moves == n * n) { board.print(); over = true; scoreboard.onGameOver(""); return; }
        turns.pop_front(); turns.push_back(p);   // next player's turn
    }
};

int main() {
    Scoreboard sb;
    TicTacToeGame g(3, {"Alice", 'X'}, {"Bob", 'O'}, sb);
    g.play(0, 0);   // Alice
    g.play(1, 1);   // Bob
    g.play(1, 0);   // Alice
    g.play(1, 1);   // Bob picks a filled cell -> rejected, still Bob's turn
    g.play(0, 2);   // Bob
    g.play(2, 0);   // Alice completes column 0 -> wins
    g.play(2, 2);   // ignored: game over
}
