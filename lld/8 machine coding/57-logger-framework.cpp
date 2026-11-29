#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
using namespace std;

enum class Level { Debug, Info, Warn, Error };
const char* name(Level l) { const char* n[] = {"DEBUG", "INFO", "WARN", "ERROR"}; return n[static_cast<int>(l)]; }

class Formatter { public: virtual string format(Level l, const string& msg) const = 0; virtual ~Formatter() = default; };
class PlainFormatter : public Formatter { public: string format(Level l, const string& m) const override { return string("[") + name(l) + "] " + m; } };
class JsonFormatter : public Formatter {
public: string format(Level l, const string& m) const override { return string("{\"level\":\"") + name(l) + "\",\"msg\":\"" + m + "\"}"; }
};

class Sink {                                       // chain link
    unique_ptr<Sink> next;
protected:
    Level minLevel;
    virtual void write(const string& line) = 0;
public:
    explicit Sink(Level min) : minLevel(min) {}
    Sink* then(unique_ptr<Sink> n) { next = std::move(n); return next.get(); }
    void handle(Level l, const string& line) {
        if (l >= minLevel) write(line);
        if (next) next->handle(l, line);
    }
    virtual ~Sink() = default;
};
class ConsoleSink : public Sink { public: using Sink::Sink; void write(const string& s) override { cout << "  console | " << s << "\n"; } };
class FileSink : public Sink { public: using Sink::Sink; void write(const string& s) override { cout << "  app.log | " << s << "\n"; } };
class AlertSink : public Sink { public: using Sink::Sink; void write(const string& s) override { cout << "  PAGER   | " << s << "\n"; } };

class Logger {
    unique_ptr<Sink> chain;
    unique_ptr<Formatter> formatter = make_unique<PlainFormatter>();
    Level level = Level::Debug;
    mutex m;
    Logger() = default;
public:
    static Logger& get() { static Logger inst; return inst; }
    void setSinks(unique_ptr<Sink> head) { lock_guard<mutex> g(m); chain = std::move(head); }
    void setFormatter(unique_ptr<Formatter> f) { lock_guard<mutex> g(m); formatter = std::move(f); }
    void setLevel(Level l) { level = l; }
    void log(Level l, const string& msg) {
        if (l < level) return;                     // global filter first (cheap)
        lock_guard<mutex> g(m);
        if (chain) chain->handle(l, formatter->format(l, msg));
    }
};

int main() {
    auto head = make_unique<ConsoleSink>(Level::Debug);
    head->then(make_unique<FileSink>(Level::Info))->then(make_unique<AlertSink>(Level::Error));
    Logger::get().setSinks(std::move(head));

    auto& log = Logger::get();
    log.log(Level::Debug, "cache miss for user:42");
    log.log(Level::Info, "order 1001 placed");
    log.log(Level::Error, "payment gateway timeout");

    cout << "switch to JSON, level WARN:\n";
    log.setFormatter(make_unique<JsonFormatter>());
    log.setLevel(Level::Warn);
    log.log(Level::Info, "this is dropped");
    log.log(Level::Warn, "retrying payment");
}
