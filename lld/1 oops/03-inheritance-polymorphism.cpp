#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class Car {
protected:
    string brand;
    int speed = 0;

public:
    explicit Car(string b) : brand(std::move(b)) {}
    virtual ~Car() = default;  // virtual destructor: safe delete via base pointer

    void start() { cout << brand << " started\n"; }   // shared by all children

    virtual void accelerate() = 0;                     // run-time polymorphism
    void accelerate(int by) { speed += by; cout << brand << " -> " << speed << " km/h (custom)\n"; }  // overload
};

class ManualCar : public Car {
    int gear = 1;
public:
    using Car::accelerate;  // keep the overload visible alongside the override
    explicit ManualCar(string b) : Car(std::move(b)) {}
    void accelerate() override {
        speed += 10;
        gear = min(5, gear + 1);
        cout << brand << " shifts to gear " << gear << ", speed " << speed << "\n";
    }
};

class ElectricCar : public Car {
    int battery = 100;
public:
    using Car::accelerate;
    explicit ElectricCar(string b) : Car(std::move(b)) {}
    void accelerate() override {
        speed += 20;
        battery -= 5;
        cout << brand << " silent boost to " << speed << ", battery " << battery << "%\n";
    }
};

int main() {
    vector<unique_ptr<Car>> garage;
    garage.push_back(make_unique<ManualCar>("Swift"));
    garage.push_back(make_unique<ElectricCar>("Tesla"));

    for (auto& car : garage) {   // same call, different behaviour
        car->start();
        car->accelerate();
        car->accelerate(15);     // compile-time overload
    }
}
