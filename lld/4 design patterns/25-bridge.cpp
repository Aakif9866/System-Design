#include <iostream>
#include <memory>
#include <string>
using namespace std;

// ---------- Implementor hierarchy ----------
class Engine {
public:
    virtual void start() = 0;
    virtual ~Engine() = default;
};
class PetrolEngine   : public Engine { public: void start() override { cout << "petrol engine: vroom\n"; } };
class DieselEngine   : public Engine { public: void start() override { cout << "diesel engine: rumble\n"; } };
class ElectricEngine : public Engine { public: void start() override { cout << "electric motor: silent hum\n"; } };

// ---------- Abstraction hierarchy ----------
class Car {
protected:
    unique_ptr<Engine> engine;   // <-- the bridge
public:
    explicit Car(unique_ptr<Engine> e) : engine(std::move(e)) {}
    virtual void drive() = 0;
    virtual ~Car() = default;
};
class Sedan : public Car {
public:
    using Car::Car;
    void drive() override { cout << "Sedan cruising with "; engine->start(); }
};
class SUV : public Car {
public:
    using Car::Car;
    void drive() override { cout << "SUV off-roading with "; engine->start(); }
};

int main() {
    // 2 car types + 3 engines = 5 classes, but 6 combinations
    Sedan(make_unique<PetrolEngine>()).drive();
    Sedan(make_unique<ElectricEngine>()).drive();
    SUV(make_unique<DieselEngine>()).drive();
    SUV(make_unique<ElectricEngine>()).drive();
}
