#include <algorithm>
#include <iostream>
#include <map>
#include <memory>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

using Paise = long long;                       // money in integer paise, never floats
struct Split { string user; Paise amount; };

// ---------- Strategy ----------
class SplitStrategy {
public:
    virtual vector<Split> calculate(Paise total, const vector<string>& users, const vector<double>& values) const = 0;
    virtual ~SplitStrategy() = default;
};
class EqualSplit : public SplitStrategy {
public:
    vector<Split> calculate(Paise total, const vector<string>& users, const vector<double>&) const override {
        vector<Split> out;
        Paise each = total / (Paise)users.size(), rem = total % (Paise)users.size();
        for (size_t i = 0; i < users.size(); i++) out.push_back({users[i], each + (i < (size_t)rem ? 1 : 0)});  // spread leftover paise
        return out;
    }
};
class ExactSplit : public SplitStrategy {
public:
    vector<Split> calculate(Paise total, const vector<string>& users, const vector<double>& v) const override {
        Paise sum = 0; vector<Split> out;
        for (size_t i = 0; i < users.size(); i++) { Paise p = (Paise)(v[i] * 100); sum += p; out.push_back({users[i], p}); }
        if (sum != total) throw invalid_argument("exact amounts must add up to total");
        return out;
    }
};
class PercentageSplit : public SplitStrategy {
public:
    vector<Split> calculate(Paise total, const vector<string>& users, const vector<double>& v) const override {
        if (accumulate(v.begin(), v.end(), 0.0) != 100.0) throw invalid_argument("percentages must add up to 100");
        vector<Split> out; Paise given = 0;
        for (size_t i = 0; i < users.size(); i++) {
            Paise p = (i + 1 == users.size()) ? total - given : (Paise)(total * v[i] / 100);
            given += p; out.push_back({users[i], p});
        }
        return out;
    }
};

class SplitFactory {
public:
    static unique_ptr<SplitStrategy> get(const string& type) {
        if (type == "exact") return make_unique<ExactSplit>();
        if (type == "percent") return make_unique<PercentageSplit>();
        return make_unique<EqualSplit>();
    }
};

class Group {
    string name;
    vector<string> members;
    map<string, Paise> net;                    // + means others owe you
public:
    Group(string n, vector<string> m) : name(std::move(n)), members(std::move(m)) {}

    void addExpense(const string& desc, const string& paidBy, double rupees, const string& type,
                    const vector<string>& users, const vector<double>& values = {}) {
        Paise total = (Paise)(rupees * 100);
        auto splits = SplitFactory::get(type)->calculate(total, users, values);
        net[paidBy] += total;
        for (auto& s : splits) net[s.user] -= s.amount;
        for (auto& m : members) if (m != paidBy) cout << "  notify " << m << ": " << paidBy << " added '" << desc << "'\n";  // observer-style
    }

    void settle() {                            // greedy: biggest debtor pays biggest creditor
        vector<pair<Paise, string>> cred, debt;
        for (auto& [u, b] : net) { if (b > 0) cred.push_back({b, u}); else if (b < 0) debt.push_back({-b, u}); }
        cout << "Settlement for " << name << ":\n";
        while (!cred.empty() && !debt.empty()) {
            sort(cred.begin(), cred.end()); sort(debt.begin(), debt.end());
            auto& c = cred.back(); auto& d = debt.back();
            Paise x = min(c.first, d.first);
            cout << "  " << d.second << " pays " << c.second << " Rs " << x / 100 << "." << (x % 100 < 10 ? "0" : "") << x % 100 << "\n";
            c.first -= x; d.first -= x;
            if (c.first == 0) cred.pop_back();
            if (d.first == 0) debt.pop_back();
        }
    }
};

int main() {
    Group goa("Goa Trip", {"Aman", "Bhavya", "Chirag"});
    goa.addExpense("Hotel", "Aman", 900, "equal", {"Aman", "Bhavya", "Chirag"});
    goa.addExpense("Dinner", "Bhavya", 300, "exact", {"Bhavya", "Chirag"}, {150, 150});
    goa.addExpense("Cab", "Chirag", 100, "percent", {"Aman", "Bhavya", "Chirag"}, {50, 25, 25});
    goa.settle();

    try { goa.addExpense("Bad", "Aman", 100, "percent", {"Aman", "Bhavya"}, {60, 30}); }
    catch (const exception& e) { cout << "Rejected: " << e.what() << "\n"; }
}
