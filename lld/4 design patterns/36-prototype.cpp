#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class NPC {
public:
    string name;
    int health, attack;
    vector<string> abilities;   // value member -> copy constructor makes a DEEP copy

    NPC(string n, int h, int a, vector<string> ab) : name(std::move(n)), health(h), attack(a), abilities(std::move(ab)) {
        cout << "  (expensive setup for " << name << ": loading model, AI tree...)\n";
    }
    virtual unique_ptr<NPC> clone() const { return make_unique<NPC>(*this); }  // copy ctor: no expensive setup
    virtual ~NPC() = default;
    void show() const {
        cout << "  " << name << " HP " << health << " ATK " << attack << " [";
        for (auto& a : abilities) cout << a << " ";
        cout << "]\n";
    }
};

class Boss : public NPC {
public:
    int phase = 1;
    using NPC::NPC;
    unique_ptr<NPC> clone() const override { return make_unique<Boss>(*this); }  // correct type through base ptr
};

class Registry {
    map<string, unique_ptr<NPC>> templates;
public:
    void add(const string& key, unique_ptr<NPC> p) { templates[key] = std::move(p); }
    unique_ptr<NPC> create(const string& key) const { return templates.at(key)->clone(); }
};

int main() {
    Registry reg;
    cout << "Building templates:\n";
    reg.add("goblin", make_unique<NPC>("Goblin", 50, 8, vector<string>{"stab"}));
    reg.add("dragon", make_unique<Boss>("Dragon", 900, 70, vector<string>{"fire", "fly"}));

    cout << "Spawning by cloning:\n";
    auto g1 = reg.create("goblin");
    auto g2 = reg.create("goblin");
    g2->name = "Goblin Archer";
    g2->abilities.push_back("shoot");   // deep copy: g1 unaffected
    auto d = reg.create("dragon");

    g1->show(); g2->show(); d->show();
    cout << "  dragon is Boss? " << boolalpha << (dynamic_cast<Boss*>(d.get()) != nullptr) << "\n";
}
