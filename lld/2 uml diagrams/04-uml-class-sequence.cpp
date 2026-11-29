// Every UML relationship, expressed in C++.
#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class PaymentMethod {                      // <<interface>>
public:
    virtual void pay(double amt) = 0;
    virtual ~PaymentMethod() = default;
};
class UPI : public PaymentMethod {         // Realisation  UPI - -▷ PaymentMethod
public:
    void pay(double amt) override { cout << "Paid " << amt << " via UPI\n"; }
};

class Animal { public: virtual string sound() { return "..."; } virtual ~Animal() = default; };
class Dog : public Animal {                // Inheritance  Dog ──▷ Animal
public:
    string sound() override { return "Woof"; }
};

class Room { public: string name; explicit Room(string n) : name(std::move(n)) {} };
class House {                              // Composition  House ◆── Room
    vector<Room> rooms;                    // rooms are created & destroyed with the house
public:
    House() { rooms.emplace_back("Kitchen"); rooms.emplace_back("Bedroom"); }
    size_t roomCount() const { return rooms.size(); }
};

class Player { public: string name; explicit Player(string n) : name(std::move(n)) {} };
class Team {                               // Aggregation  Team ◇── Player
    vector<Player*> players;               // team doesn't own players
public:
    void add(Player* p) { players.push_back(p); }
    size_t size() const { return players.size(); }
};

class Document { public: string text = "Hello UML"; };
class Printer {                            // Dependency  Printer - -> Document
public:
    void print(const Document& d) { cout << "Printing: " << d.text << "\n"; }
};

int main() {
    unique_ptr<PaymentMethod> pm = make_unique<UPI>();
    pm->pay(250);

    Dog d; cout << "Dog says " << d.sound() << "\n";

    House h; cout << "House has " << h.roomCount() << " rooms\n";

    Player virat("Virat"), rohit("Rohit");
    {
        Team india; india.add(&virat); india.add(&rohit);
        cout << "Team size " << india.size() << "\n";
    }   // team gone, players still alive
    cout << virat.name << " still exists after team is destroyed\n";

    Printer().print(Document{});
}
