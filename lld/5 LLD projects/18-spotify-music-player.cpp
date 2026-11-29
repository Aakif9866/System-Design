#include <algorithm>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <vector>
using namespace std;

struct Song { string title, artist; };
struct Playlist { string name; vector<Song> songs; };

// ---------- Adapter: vendor device APIs ----------
class BluetoothSpeakerAPI { public: void playSoundViaBluetooth(const string& d) { cout << "  [Bluetooth speaker] " << d << "\n"; } };
class HeadphonesAPI       { public: void plugAndPlay(const string& d) { cout << "  [Wired headphones] " << d << "\n"; } };

class IAudioOutputDevice { public: virtual void play(const Song& s) = 0; virtual ~IAudioOutputDevice() = default; };
class BluetoothAdapter : public IAudioOutputDevice {
    BluetoothSpeakerAPI api;
public:
    void play(const Song& s) override { api.playSoundViaBluetooth(s.title + " - " + s.artist); }
};
class WiredAdapter : public IAudioOutputDevice {
    HeadphonesAPI api;
public:
    void play(const Song& s) override { api.plugAndPlay(s.title + " - " + s.artist); }
};

enum class DeviceType { Bluetooth, Wired };
class DeviceFactory {                                   // Factory
public:
    static unique_ptr<IAudioOutputDevice> create(DeviceType t) {
        if (t == DeviceType::Bluetooth) return make_unique<BluetoothAdapter>();
        return make_unique<WiredAdapter>();
    }
};

// ---------- Strategy: play order ----------
class PlayStrategy {
public:
    virtual void setPlaylist(const Playlist& p) = 0;
    virtual bool hasNext() = 0;
    virtual const Song& next() = 0;
    virtual ~PlayStrategy() = default;
};
class SequentialStrategy : public PlayStrategy {
    const Playlist* pl = nullptr; size_t i = 0;
public:
    void setPlaylist(const Playlist& p) override { pl = &p; i = 0; }
    bool hasNext() override { return i < pl->songs.size(); }
    const Song& next() override { return pl->songs[i++]; }
};
class RandomStrategy : public PlayStrategy {
    const Playlist* pl = nullptr; vector<size_t> order; size_t i = 0;
public:
    void setPlaylist(const Playlist& p) override {
        pl = &p; i = 0; order.resize(p.songs.size());
        for (size_t k = 0; k < order.size(); k++) order[k] = k;
        shuffle(order.begin(), order.end(), mt19937(42));   // no repeats until all played
    }
    bool hasNext() override { return i < order.size(); }
    const Song& next() override { return pl->songs[order[i++]]; }
};

// ---------- Facade ----------
class MusicPlayer {
    unique_ptr<IAudioOutputDevice> device;
    unique_ptr<PlayStrategy> strategy = make_unique<SequentialStrategy>();
public:
    void connect(DeviceType t) { device = DeviceFactory::create(t); }
    void setStrategy(unique_ptr<PlayStrategy> s) { strategy = std::move(s); }
    void playAll(const Playlist& p) {
        if (!device) { cout << "No device connected\n"; return; }
        cout << "Playing '" << p.name << "'\n";
        strategy->setPlaylist(p);
        while (strategy->hasNext()) device->play(strategy->next());
    }
};

int main() {
    Playlist chill{"Chill Vibes", {{"Kesariya", "Arijit Singh"}, {"Ilahi", "Arijit Singh"}, {"Iktara", "Kavita Seth"}, {"Kun Faya Kun", "A.R. Rahman"}}};

    MusicPlayer player;
    player.connect(DeviceType::Bluetooth);
    player.playAll(chill);

    player.connect(DeviceType::Wired);
    player.setStrategy(make_unique<RandomStrategy>());
    player.playAll(chill);
}
