#include <atomic>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
using namespace std;

// ---------- 1) Double-checked locking (to understand the idea) ----------
class ConfigManager {
    static atomic<ConfigManager*> instance;
    static mutex mtx;
    ConfigManager() { cout << "ConfigManager created (once!)\n"; }
public:
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

    static ConfigManager* getInstance() {
        ConfigManager* p = instance.load();
        if (!p) {                                  // 1st check: no lock (fast path)
            lock_guard<mutex> lock(mtx);
            p = instance.load();
            if (!p) {                              // 2nd check: inside lock
                p = new ConfigManager();
                instance.store(p);
            }
        }
        return p;
    }
    string get(const string& key) { return key == "env" ? "production" : "?"; }
};
atomic<ConfigManager*> ConfigManager::instance{nullptr};
mutex ConfigManager::mtx;

// ---------- 2) Meyers' singleton (what you should actually write) ----------
class Logger {
    Logger() { cout << "Logger created (once!)\n"; }
public:
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    static Logger& getInstance() {
        static Logger inst;   // C++11 guarantees thread-safe, lazy init
        return inst;
    }
    void log(const string& msg) { cout << "[LOG] " << msg << "\n"; }
};

int main() {
    vector<thread> threads;
    for (int i = 0; i < 8; i++)
        threads.emplace_back([] { ConfigManager::getInstance(); Logger::getInstance(); });
    for (auto& t : threads) t.join();

    Logger::getInstance().log("env = " + ConfigManager::getInstance()->get("env"));
    cout << boolalpha << "same logger? "
         << (&Logger::getInstance() == &Logger::getInstance()) << "\n";
}
