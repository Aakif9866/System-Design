#include <iostream>
#include <memory>
#include <string>
using namespace std;

class Character {                      // Component
public:
    virtual string abilities() const = 0;
    virtual int power() const = 0;
    virtual ~Character() = default;
};

class Mario : public Character {       // Concrete component
public:
    string abilities() const override { return "Mario"; }
    int power() const override { return 10; }
};

class PowerUp : public Character {     // Base decorator: is-a AND has-a Character
protected:
    unique_ptr<Character> inner;
public:
    explicit PowerUp(unique_ptr<Character> c) : inner(std::move(c)) {}
};

class Mushroom : public PowerUp {
public:
    using PowerUp::PowerUp;
    string abilities() const override { return inner->abilities() + " + HeightUp"; }
    int power() const override { return inner->power() + 5; }
};
class Star : public PowerUp {
public:
    using PowerUp::PowerUp;
    string abilities() const override { return inner->abilities() + " + Invincible"; }
    int power() const override { return inner->power() * 2; }
};
class Flower : public PowerUp {
public:
    using PowerUp::PowerUp;
    string abilities() const override { return inner->abilities() + " + Fireball"; }
    int power() const override { return inner->power() + 20; }
};

void show(const Character& c) { cout << c.abilities() << "  (power " << c.power() << ")\n"; }

int main() {
    unique_ptr<Character> mario = make_unique<Mario>();
    show(*mario);

    mario = make_unique<Mushroom>(std::move(mario));
    show(*mario);

    mario = make_unique<Star>(std::move(mario));
    show(*mario);

    mario = make_unique<Flower>(std::move(mario));
    show(*mario);
}
