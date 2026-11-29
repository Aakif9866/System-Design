// URL shortener core: ID ranges per server + base62 encoding + cache-aside redirect.
#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

const string ALPHABET = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";

string toBase62(unsigned long long n) {
    if (n == 0) return "0";
    string s;
    while (n) { s += ALPHABET[n % 62]; n /= 62; }
    return string(s.rbegin(), s.rend());
}
unsigned long long fromBase62(const string& s) {
    unsigned long long n = 0;
    for (char c : s) n = n * 62 + ALPHABET.find(c);
    return n;
}

// Coordinator hands out ID ranges (ZooKeeper / DB row in real life)
class RangeCoordinator {
    unsigned long long next = 100'000'000'000ULL;   // start high so codes are 7 chars
    const unsigned long long size = 1000;
public:
    pair<unsigned long long, unsigned long long> allocate() { auto start = next; next += size; return {start, start + size}; }
};

class AppServer {
    string name; RangeCoordinator& coord;
    unsigned long long cur = 0, end = 0;
    unordered_map<string, string>& db;                // shared DB
    unordered_map<string, string> cache;              // per-server cache
public:
    AppServer(string n, RangeCoordinator& c, unordered_map<string, string>& d) : name(std::move(n)), coord(c), db(d) {}
    string shorten(const string& longUrl) {
        if (cur == end) { tie(cur, end) = coord.allocate(); cout << "  " << name << " got id range [" << cur << ", " << end << ")\n"; }
        string code = toBase62(cur++);
        db[code] = longUrl;
        return "sho.rt/" + code;
    }
    string redirect(const string& code) {
        if (auto it = cache.find(code); it != cache.end()) return "302 -> " + it->second + " (cache)";
        auto it = db.find(code);
        if (it == db.end()) return "404";
        cache[code] = it->second;
        return "302 -> " + it->second + " (db)";
    }
};

int main() {
    RangeCoordinator coord;
    unordered_map<string, string> db;
    AppServer a("server-A", coord, db), b("server-B", coord, db);

    string s1 = a.shorten("https://www.youtube.com/watch?v=coder-army-lld-lecture-1");
    string s2 = b.shorten("https://en.wikipedia.org/wiki/Consistent_hashing");
    string s3 = a.shorten("https://github.com/donnemartin/system-design-primer");
    cout << s1 << "\n" << s2 << "\n" << s3 << "\n";

    string code = s2.substr(7);
    cout << "decode " << code << " -> id " << fromBase62(code) << "\n";
    cout << a.redirect(code) << "\n" << a.redirect(code) << "\n" << a.redirect("nope") << "\n";
}
