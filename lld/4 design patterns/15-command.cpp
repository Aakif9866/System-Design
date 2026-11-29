#include <iostream>
#include <memory>
#include <stack>
#include <vector>
using namespace std;

// ---------- Receivers ----------
class Light {
public:
    void on()  { cout << "  Light is ON\n"; }
    void off() { cout << "  Light is OFF\n"; }
};
class Fan {
    int speed = 0;
public:
    void setSpeed(int s) { speed = s; cout << "  Fan speed " << speed << "\n"; }
    int getSpeed() const { return speed; }
};

// ---------- Command ----------
class Command {
public:
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual ~Command() = default;
};
class LightOnCommand : public Command {
    Light& light;
public:
    explicit LightOnCommand(Light& l) : light(l) {}
    void execute() override { light.on(); }
    void undo() override { light.off(); }
};
class FanSpeedCommand : public Command {
    Fan& fan; int newSpeed, prevSpeed = 0;   // remembers state for undo
public:
    FanSpeedCommand(Fan& f, int s) : fan(f), newSpeed(s) {}
    void execute() override { prevSpeed = fan.getSpeed(); fan.setSpeed(newSpeed); }
    void undo() override { fan.setSpeed(prevSpeed); }
};

// ---------- Invoker ----------
class RemoteControl {
    vector<unique_ptr<Command>> buttons;
    stack<Command*> history;
public:
    int setButton(unique_ptr<Command> c) { buttons.push_back(std::move(c)); return (int)buttons.size() - 1; }
    void press(int i) { cout << "Press " << i << "\n"; buttons[i]->execute(); history.push(buttons[i].get()); }
    void undo() {
        if (history.empty()) { cout << "Nothing to undo\n"; return; }
        cout << "Undo\n"; history.top()->undo(); history.pop();
    }
};

int main() {
    Light light; Fan fan;
    RemoteControl remote;
    int b0 = remote.setButton(make_unique<LightOnCommand>(light));
    int b1 = remote.setButton(make_unique<FanSpeedCommand>(fan, 3));
    int b2 = remote.setButton(make_unique<FanSpeedCommand>(fan, 5));

    remote.press(b0);
    remote.press(b1);
    remote.press(b2);
    remote.undo();   // fan back to 3
    remote.undo();   // fan back to 0
    remote.undo();   // light off
    remote.undo();
}
