#include <iostream>
#include <string>
using namespace std;

// ---------- Complex subsystems ----------
class PowerSupply { public: void on() { cout << "  PSU: power on\n"; } };
class Cooling     { public: void startFans() { cout << "  Cooling: fans spinning\n"; } };
class Bios        { public: bool post() { cout << "  BIOS: POST check passed\n"; return true; } };
class Memory      { public: void selfTest() { cout << "  RAM: 16GB OK\n"; } };
class Disk        { public: void spinUp() { cout << "  Disk: ready\n"; } };
class OperatingSystem { public: void load() { cout << "  OS: welcome!\n"; } };

// ---------- Facade ----------
class ComputerFacade {
    PowerSupply psu; Cooling cooling; Bios bios; Memory ram; Disk disk; OperatingSystem os;
public:
    void start() {
        cout << "Pressing power button...\n";
        psu.on();
        cooling.startFans();
        if (!bios.post()) { cout << "Boot failed\n"; return; }
        ram.selfTest();
        disk.spinUp();
        os.load();
    }
};

int main() {
    ComputerFacade pc;
    pc.start();   // one call instead of six
}
