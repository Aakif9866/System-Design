#include <cmath>
#include <iostream>
#include <memory>
#include <string>
using namespace std;

enum class Color { White, Black };
class Board;

class Piece {
public:
    Color color;
    explicit Piece(Color c) : color(c) {}
    virtual bool canMove(const Board& b, int r1, int c1, int r2, int c2) const = 0;
    virtual char symbol() const = 0;
    char display() const { return color == Color::White ? symbol() : char(tolower(symbol())); }
    virtual ~Piece() = default;
};

class Board {
    unique_ptr<Piece> grid[8][8];
public:
    Piece* at(int r, int c) const { return grid[r][c].get(); }
    void set(int r, int c, unique_ptr<Piece> p) { grid[r][c] = std::move(p); }
    unique_ptr<Piece> take(int r, int c) { return std::move(grid[r][c]); }
    bool pathClear(int r1, int c1, int r2, int c2) const {          // shared by rook, bishop, queen
        int dr = (r2 > r1) - (r2 < r1), dc = (c2 > c1) - (c2 < c1);
        for (int r = r1 + dr, c = c1 + dc; r != r2 || c != c2; r += dr, c += dc)
            if (grid[r][c]) return false;
        return true;
    }
    void print() const {
        for (int r = 7; r >= 0; r--) {
            cout << "  " << r + 1 << " ";
            for (int c = 0; c < 8; c++) cout << (grid[r][c] ? grid[r][c]->display() : '.') << ' ';
            cout << "\n";
        }
        cout << "    a b c d e f g h\n";
    }
};

class Rook : public Piece { public: using Piece::Piece; char symbol() const override { return 'R'; }
    bool canMove(const Board& b, int r1, int c1, int r2, int c2) const override { return (r1 == r2 || c1 == c2) && b.pathClear(r1, c1, r2, c2); } };
class Bishop : public Piece { public: using Piece::Piece; char symbol() const override { return 'B'; }
    bool canMove(const Board& b, int r1, int c1, int r2, int c2) const override { return abs(r1 - r2) == abs(c1 - c2) && b.pathClear(r1, c1, r2, c2); } };
class Queen : public Piece { public: using Piece::Piece; char symbol() const override { return 'Q'; }
    bool canMove(const Board& b, int r1, int c1, int r2, int c2) const override {
        return (r1 == r2 || c1 == c2 || abs(r1 - r2) == abs(c1 - c2)) && b.pathClear(r1, c1, r2, c2); } };
class Knight : public Piece { public: using Piece::Piece; char symbol() const override { return 'N'; }
    bool canMove(const Board&, int r1, int c1, int r2, int c2) const override { int dr = abs(r1 - r2), dc = abs(c1 - c2); return dr * dc == 2; } };
class King : public Piece { public: using Piece::Piece; char symbol() const override { return 'K'; }
    bool canMove(const Board&, int r1, int c1, int r2, int c2) const override { return max(abs(r1 - r2), abs(c1 - c2)) == 1; } };
class Pawn : public Piece { public: using Piece::Piece; char symbol() const override { return 'P'; }
    bool canMove(const Board& b, int r1, int c1, int r2, int c2) const override {
        int dir = color == Color::White ? 1 : -1, start = color == Color::White ? 1 : 6;
        if (c1 == c2 && !b.at(r2, c2)) {
            if (r2 - r1 == dir) return true;
            if (r1 == start && r2 - r1 == 2 * dir && !b.at(r1 + dir, c1)) return true;
        }
        return abs(c2 - c1) == 1 && r2 - r1 == dir && b.at(r2, c2);   // diagonal capture
    } };

class PieceFactory {
public:
    static unique_ptr<Piece> create(char t, Color c) {
        switch (t) {
            case 'R': return make_unique<Rook>(c);   case 'N': return make_unique<Knight>(c);
            case 'B': return make_unique<Bishop>(c); case 'Q': return make_unique<Queen>(c);
            case 'K': return make_unique<King>(c);   default:  return make_unique<Pawn>(c);
        }
    }
};

class ChessGame {
    Board board;
    Color turn = Color::White;

    bool kingInCheck(Color c) const {
        int kr = -1, kc = -1;
        for (int r = 0; r < 8; r++) for (int col = 0; col < 8; col++) {
            Piece* p = board.at(r, col);
            if (p && p->color == c && p->symbol() == 'K') { kr = r; kc = col; }
        }
        for (int r = 0; r < 8; r++) for (int col = 0; col < 8; col++) {
            Piece* p = board.at(r, col);
            if (p && p->color != c && p->canMove(board, r, col, kr, kc)) return true;
        }
        return false;
    }
public:
    ChessGame() {
        const string back = "RNBQKBNR";
        for (int c = 0; c < 8; c++) {
            board.set(0, c, PieceFactory::create(back[c], Color::White));
            board.set(1, c, PieceFactory::create('P', Color::White));
            board.set(6, c, PieceFactory::create('P', Color::Black));
            board.set(7, c, PieceFactory::create(back[c], Color::Black));
        }
    }

    bool move(const string& from, const string& to) {      // e.g. "e2", "e4"
        int c1 = from[0] - 'a', r1 = from[1] - '1', c2 = to[0] - 'a', r2 = to[1] - '1';
        string who = turn == Color::White ? "White" : "Black";
        Piece* p = board.at(r1, c1);
        if (!p || p->color != turn) { cout << who << " " << from << "-" << to << ": no own piece there\n"; return false; }
        if (Piece* d = board.at(r2, c2); d && d->color == turn) { cout << who << " " << from << "-" << to << ": own piece at target\n"; return false; }
        if (!p->canMove(board, r1, c1, r2, c2)) { cout << who << " " << from << "-" << to << ": illegal for " << p->symbol() << "\n"; return false; }

        auto captured = board.take(r2, c2);                 // simulate
        board.set(r2, c2, board.take(r1, c1));
        if (kingInCheck(turn)) {                            // undo if it exposes own king
            board.set(r1, c1, board.take(r2, c2));
            board.set(r2, c2, std::move(captured));
            cout << who << " " << from << "-" << to << ": would leave king in check\n";
            return false;
        }
        cout << who << " " << from << "-" << to << (captured ? " captures!" : "") << "\n";
        turn = turn == Color::White ? Color::Black : Color::White;
        if (kingInCheck(turn)) cout << "  CHECK!\n";
        return true;
    }
    void print() const { board.print(); }
};

int main() {
    ChessGame g;
    g.move("e2", "e4");
    g.move("e7", "e5");
    g.move("d1", "h5");   // queen out
    g.move("b8", "c6");
    g.move("f1", "c4");
    g.move("a8", "a5");   // Black tries: rook blocked by its own pawn -> illegal
    g.move("g8", "f6");   // the blunder
    g.move("h5", "f7");   // Scholar's mate: queen takes f7 with check
    g.move("e8", "f7");   // king can capture? no: bishop on c4 guards f7
    g.print();
}
