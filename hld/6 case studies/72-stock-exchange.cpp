// Minimal limit order book with price-time priority (one symbol, single thread).
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <string>
using namespace std;

struct Order { int id; string side; int price, qty; };

class OrderBook {
    map<int, deque<Order>, greater<int>> bids;       // highest price first
    map<int, deque<Order>> asks;                     // lowest price first

    template <typename Book>
    void match(Order& in, Book& book, bool crosses(int, int)) {
        while (in.qty > 0 && !book.empty() && crosses(in.price, book.begin()->first)) {
            auto& level = book.begin()->second;
            Order& resting = level.front();          // oldest order at the best price
            int q = min(in.qty, resting.qty);
            cout << "  TRADE " << q << " @ " << book.begin()->first << " (order " << in.id << " vs " << resting.id << ")\n";
            in.qty -= q; resting.qty -= q;
            if (resting.qty == 0) level.pop_front();
            if (level.empty()) book.erase(book.begin());
        }
    }
public:
    void submit(Order o) {
        cout << o.side << " " << o.qty << " @ " << o.price << " (order " << o.id << ")\n";
        if (o.side == "BUY") {
            match(o, asks, [](int buy, int ask) { return buy >= ask; });
            if (o.qty) bids[o.price].push_back(o);
        } else {
            match(o, bids, [](int sell, int bid) { return sell <= bid; });
            if (o.qty) asks[o.price].push_back(o);
        }
    }
    void print() const {
        cout << "  book: bids";
        for (auto& [p, q] : bids) { int t = 0; for (auto& o : q) t += o.qty; cout << " " << t << "@" << p; }
        cout << " | asks";
        for (auto& [p, q] : asks) { int t = 0; for (auto& o : q) t += o.qty; cout << " " << t << "@" << p; }
        cout << "\n";
    }
};

int main() {
    OrderBook book;
    book.submit({1, "BUY", 100, 200});
    book.submit({2, "BUY", 101, 300});
    book.submit({3, "SELL", 102, 400});
    book.submit({4, "BUY", 101, 100});     // same price as order 2, but later in time
    book.print();
    book.submit({5, "SELL", 101, 350});    // fills order 2 fully (older) then 50 of order 4
    book.print();
    book.submit({6, "BUY", 103, 500});     // sweeps the 102 ask, rests the remainder at 103
    book.print();
}
