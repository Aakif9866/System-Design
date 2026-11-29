#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
using namespace std;

class HttpRequest {
    string url, method, body;
    map<string, string> headers;
    int timeout;
    HttpRequest() = default;          // only the Builder can create one
public:
    void print() const {
        cout << method << " " << url << " (timeout " << timeout << "s)\n";
        for (auto& [k, v] : headers) cout << "  " << k << ": " << v << "\n";
        if (!body.empty()) cout << "  body: " << body << "\n";
    }

    // ---------- Classic fluent builder ----------
    class Builder {
        string url_, method_ = "GET", body_;
        map<string, string> headers_;
        int timeout_ = 30;
    public:
        explicit Builder(string url) : url_(std::move(url)) {}   // required field in constructor
        Builder& method(const string& m) { method_ = m; return *this; }
        Builder& header(const string& k, const string& v) { headers_[k] = v; return *this; }
        Builder& body(const string& b) { body_ = b; return *this; }
        Builder& timeout(int s) { timeout_ = s; return *this; }

        HttpRequest build() const {
            if (method_ == "POST" && body_.empty()) throw invalid_argument("POST needs a body");
            HttpRequest r;
            r.url = url_; r.method = method_; r.body = body_; r.headers = headers_; r.timeout = timeout_;
            return r;
        }
    };
};

// ---------- Step builder: order enforced by types ----------
struct Pizza { string size, crust, topping; };

class PizzaBuilder {
    Pizza p;
public:
    struct ToppingStep { Pizza p; Pizza topping(const string& t) { p.topping = t; return p; } };
    struct CrustStep   { Pizza p; ToppingStep crust(const string& c) { p.crust = c; return {p}; } };
    CrustStep size(const string& s) { p.size = s; return {p}; }
};

int main() {
    auto get = HttpRequest::Builder("https://api.zomato.com/menu").header("Accept", "json").build();
    get.print();

    auto post = HttpRequest::Builder("https://api.zomato.com/order")
                    .method("POST").header("Auth", "Bearer xyz").body("{\"item\":42}").timeout(10).build();
    post.print();

    try { HttpRequest::Builder("https://x.com").method("POST").build(); }
    catch (const exception& e) { cout << "Validation failed: " << e.what() << "\n"; }

    Pizza pz = PizzaBuilder().size("large").crust("thin").topping("paneer");  // can't skip or reorder steps
    cout << "Pizza: " << pz.size << ", " << pz.crust << ", " << pz.topping << "\n";
}
