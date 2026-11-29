#include <iostream>
#include <memory>
#include <string>
using namespace std;

// --- Strategy interfaces ---
class Walkable { public: virtual void walk() = 0; virtual ~Walkable() = default; };
class Talkable { public: virtual void talk() = 0; virtual ~Talkable() = default; };
class Flyable  { public: virtual void fly()  = 0; virtual ~Flyable()  = default; };

// --- Concrete strategies ---
class NormalWalk : public Walkable { public: void walk() override { cout << "  walks normally\n"; } };
class NoWalk     : public Walkable { public: void walk() override { cout << "  cannot walk\n"; } };
class NormalTalk : public Talkable { public: void talk() override { cout << "  talks: hello!\n"; } };
class NoTalk     : public Talkable { public: void talk() override { cout << "  cannot talk\n"; } };
class WingFly    : public Flyable  { public: void fly()  override { cout << "  flies with wings\n"; } };
class JetFly     : public Flyable  { public: void fly()  override { cout << "  flies with a jetpack\n"; } };
class NoFly      : public Flyable  { public: void fly()  override { cout << "  cannot fly\n"; } };

// --- Context ---
class Robot {
    string name;
    unique_ptr<Walkable> walker;
    unique_ptr<Talkable> talker;
    unique_ptr<Flyable> flyer;
public:
    Robot(string n, unique_ptr<Walkable> w, unique_ptr<Talkable> t, unique_ptr<Flyable> f)
        : name(std::move(n)), walker(std::move(w)), talker(std::move(t)), flyer(std::move(f)) {}

    void setFlyer(unique_ptr<Flyable> f) { flyer = std::move(f); }  // swap at run time

    void perform() {
        cout << name << ":\n";
        walker->walk();
        talker->talk();
        flyer->fly();
    }
};

int main() {
    Robot companion("Companion", make_unique<NormalWalk>(), make_unique<NormalTalk>(), make_unique<NoFly>());
    Robot worker("Worker", make_unique<NoWalk>(), make_unique<NoTalk>(), make_unique<WingFly>());
    companion.perform();
    worker.perform();

    cout << "-- upgrading companion --\n";
    companion.setFlyer(make_unique<JetFly>());
    companion.perform();
}
