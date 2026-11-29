#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Observer { public: virtual void update() = 0; virtual ~Observer() = default; };

class Subject {
public:
    virtual void attach(Observer* o) = 0;
    virtual void detach(Observer* o) = 0;
    virtual void notifyAll() = 0;
    virtual ~Subject() = default;
};

class YouTubeChannel : public Subject {
    string name, latestVideo;
    vector<Observer*> subscribers;
public:
    explicit YouTubeChannel(string n) : name(std::move(n)) {}
    void attach(Observer* o) override { subscribers.push_back(o); }
    void detach(Observer* o) override { subscribers.erase(remove(subscribers.begin(), subscribers.end(), o), subscribers.end()); }
    void notifyAll() override { for (auto* o : subscribers) o->update(); }

    void upload(const string& title) {
        latestVideo = title;
        cout << "\n[" << name << "] uploaded: " << title << "\n";
        notifyAll();
    }
    string getLatest() const { return latestVideo; }  // observers PULL data
};

class EmailSubscriber : public Observer {
    string email; YouTubeChannel& ch;
public:
    EmailSubscriber(string e, YouTubeChannel& c) : email(std::move(e)), ch(c) {}
    void update() override { cout << "  Email to " << email << ": new video '" << ch.getLatest() << "'\n"; }
};

class MobileSubscriber : public Observer {
    string user; YouTubeChannel& ch;
public:
    MobileSubscriber(string u, YouTubeChannel& c) : user(std::move(u)), ch(c) {}
    void update() override { cout << "  Push to @" << user << ": " << ch.getLatest() << "\n"; }
};

int main() {
    YouTubeChannel coderArmy("CoderArmy");
    EmailSubscriber a("aman@mail.com", coderArmy);
    MobileSubscriber b("riya", coderArmy);

    coderArmy.attach(&a);
    coderArmy.attach(&b);
    coderArmy.upload("Observer Pattern in C++");

    coderArmy.detach(&a);   // unsubscribe
    coderArmy.upload("Decorator Pattern in C++");
}
