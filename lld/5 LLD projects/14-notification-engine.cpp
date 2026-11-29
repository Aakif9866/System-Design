#include <ctime>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

// ---------- Decorator: build the content ----------
class INotification { public: virtual string content() const = 0; virtual ~INotification() = default; };
class SimpleNotification : public INotification {
    string text;
public:
    explicit SimpleNotification(string t) : text(std::move(t)) {}
    string content() const override { return text; }
};
class NotificationDecorator : public INotification {
protected:
    unique_ptr<INotification> inner;
public:
    explicit NotificationDecorator(unique_ptr<INotification> n) : inner(std::move(n)) {}
};
class TimestampDecorator : public NotificationDecorator {
public:
    using NotificationDecorator::NotificationDecorator;
    string content() const override { return "[2026-11-29 10:00] " + inner->content(); }
};
class SignatureDecorator : public NotificationDecorator {
    string sig;
public:
    SignatureDecorator(unique_ptr<INotification> n, string s) : NotificationDecorator(std::move(n)), sig(std::move(s)) {}
    string content() const override { return inner->content() + "\n    -- " + sig; }
};

// ---------- Strategy: delivery channels ----------
class NotificationStrategy { public: virtual void send(const string& c) = 0; virtual ~NotificationStrategy() = default; };
class EmailStrategy : public NotificationStrategy { string to; public: explicit EmailStrategy(string t) : to(std::move(t)) {} void send(const string& c) override { cout << "  EMAIL to " << to << ":\n    " << c << "\n"; } };
class SmsStrategy   : public NotificationStrategy { string ph;  public: explicit SmsStrategy(string p) : ph(std::move(p)) {}  void send(const string& c) override { cout << "  SMS to " << ph << ":\n    " << c << "\n"; } };
class PushStrategy  : public NotificationStrategy { public: void send(const string& c) override { cout << "  PUSH:\n    " << c << "\n"; } };

// ---------- Observer ----------
class Observer { public: virtual void update(const INotification& n) = 0; virtual ~Observer() = default; };
class NotificationObservable {
    vector<Observer*> observers;
public:
    void attach(Observer* o) { observers.push_back(o); }
    void publish(const INotification& n) { for (auto* o : observers) o->update(n); }
};
class Logger : public Observer {
public:
    void update(const INotification& n) override { cout << "  [log] " << n.content().size() << " chars published\n"; }
};
class NotificationEngine : public Observer {
    vector<unique_ptr<NotificationStrategy>> channels;
public:
    void addChannel(unique_ptr<NotificationStrategy> s) { channels.push_back(std::move(s)); }
    void update(const INotification& n) override { for (auto& c : channels) c->send(n.content()); }
};

// ---------- Singleton entry point ----------
class NotificationService {
    NotificationObservable observable;
    vector<unique_ptr<INotification>> history;
    NotificationService() = default;
public:
    static NotificationService& get() { static NotificationService s; return s; }
    NotificationObservable& bus() { return observable; }
    void send(unique_ptr<INotification> n) {
        observable.publish(*n);
        history.push_back(std::move(n));
    }
};

int main() {
    Logger logger;
    NotificationEngine engine;
    engine.addChannel(make_unique<EmailStrategy>("riya@mail.com"));
    engine.addChannel(make_unique<SmsStrategy>("+91-98xxxxxx10"));
    engine.addChannel(make_unique<PushStrategy>());

    auto& svc = NotificationService::get();
    svc.bus().attach(&logger);
    svc.bus().attach(&engine);

    unique_ptr<INotification> n = make_unique<SimpleNotification>("Your order #42 is out for delivery!");
    n = make_unique<TimestampDecorator>(std::move(n));
    n = make_unique<SignatureDecorator>(std::move(n), "Team Zomato");
    svc.send(std::move(n));
}
