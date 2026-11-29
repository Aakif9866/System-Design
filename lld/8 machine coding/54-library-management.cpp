#include <algorithm>
#include <iostream>
#include <map>
#include <memory>
#include <queue>
#include <string>
#include <vector>
using namespace std;

enum class CopyStatus { Available, Loaned, OnHold };
struct BookCopy { string barcode; string isbn; CopyStatus status = CopyStatus::Available; string holdFor{}; };
struct Book { string isbn, title, author; };
struct Member { string id, name; int activeLoans = 0; };
struct Loan { string barcode, memberId; int due; };

class FinePolicy { public: virtual int fine(int daysLate) const = 0; virtual ~FinePolicy() = default; };
class CappedFine : public FinePolicy {
public:
    int fine(int daysLate) const override { return min(200, max(0, daysLate) * 10); }   // Rs 10/day, max Rs 200
};

class Library {
    map<string, Book> books;
    map<string, BookCopy> copies;
    map<string, Member> members;
    map<string, Loan> loans;                       // barcode -> loan
    map<string, queue<string>> reservations;       // isbn -> member ids
    unique_ptr<FinePolicy> fines = make_unique<CappedFine>();
public:
    void addBook(const Book& b, int count) {
        books[b.isbn] = b;
        for (int i = 1; i <= count; i++) { string bc = b.isbn + "-" + to_string(i); copies[bc] = {bc, b.isbn}; }
    }
    void addMember(const Member& m) { members[m.id] = m; }

    vector<Book> search(const string& q) {
        vector<Book> out;
        for (auto& [isbn, b] : books) if (b.title.find(q) != string::npos || b.author.find(q) != string::npos) out.push_back(b);
        return out;
    }
    void borrow(const string& memberId, const string& isbn, int day) {
        Member& m = members.at(memberId);
        if (m.activeLoans >= 3) { cout << "  " << m.name << ": loan limit reached\n"; return; }
        for (auto& [bc, c] : copies)
            if (c.isbn == isbn && (c.status == CopyStatus::Available || (c.status == CopyStatus::OnHold && c.holdFor == memberId))) {
                c.status = CopyStatus::Loaned; c.holdFor.clear();
                loans[bc] = {bc, memberId, day + 14};
                m.activeLoans++;
                cout << "  " << m.name << " borrows " << books[isbn].title << " (" << bc << "), due day " << day + 14 << "\n";
                return;
            }
        reservations[isbn].push(memberId);
        cout << "  " << m.name << ": all copies out, reserved (position " << reservations[isbn].size() << ")\n";
    }
    void giveBack(const string& barcode, int day) {
        Loan loan = loans.at(barcode);
        loans.erase(barcode);
        Member& m = members.at(loan.memberId);
        m.activeLoans--;
        int fine = fines->fine(day - loan.due);
        cout << "  " << m.name << " returns " << barcode << (fine ? ", fine Rs " + to_string(fine) : ", on time") << "\n";
        BookCopy& c = copies.at(barcode);
        auto& q = reservations[c.isbn];
        if (!q.empty()) {                          // next in line gets it
            c.status = CopyStatus::OnHold; c.holdFor = q.front(); q.pop();
            cout << "    notify " << members[c.holdFor].name << ": your reserved copy is ready\n";
        } else c.status = CopyStatus::Available;
    }
};

int main() {
    Library lib;
    lib.addBook({"978-1", "Designing Data-Intensive Applications", "Martin Kleppmann"}, 1);
    lib.addBook({"978-2", "Clean Code", "Robert Martin"}, 2);
    lib.addMember({"m1", "Riya"}); lib.addMember({"m2", "Kabir"});

    for (auto& b : lib.search("Martin")) cout << "found: " << b.title << "\n";
    lib.borrow("m1", "978-1", 1);
    lib.borrow("m2", "978-1", 2);      // reserved
    lib.giveBack("978-1-1", 20);       // 5 days late -> fine; Kabir notified
    lib.borrow("m2", "978-1", 21);     // Kabir collects the held copy
}
