#include <iostream>
#include <memory>
#include <string>
using namespace std;

// ---------- Abstraction: callers only know WHAT a car can do ----------
class Car {
public:
    virtual void start() = 0;
    virtual void accelerate(int by) = 0;
    virtual void brake(int by) = 0;
    virtual ~Car() = default;
};

// ---------- Encapsulation: data is private and always valid ----------
class SportsCar : public Car {
    string brand;
    int speed = 0;      // nobody outside can set this directly
    bool running = false;

public:
    explicit SportsCar(string b) : brand(std::move(b)) {}

    void start() override {
        running = true;
        cout << brand << " engine started\n";
    }
    void accelerate(int by) override {
        if (!running) { cout << "Start the engine first!\n"; return; }
        speed += by;
        cout << "Speed: " << speed << " km/h\n";
    }
    void brake(int by) override {
        speed = max(0, speed - by);  // guard: speed never goes negative
        cout << "Speed: " << speed << " km/h\n";
    }
    int getSpeed() const { return speed; }  // read-only access
};

int main() {
    unique_ptr<Car> car = make_unique<SportsCar>("Ferrari");
    car->accelerate(30);  // rejected: not started
    car->start();
    car->accelerate(60);
    car->brake(100);      // clamps to 0 instead of -40
}
