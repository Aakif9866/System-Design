// LRU cache (O(1) get/put) used in a cache-aside read path.
#include <iostream>
#include <list>
#include <optional>
#include <string>
#include <unordered_map>
using namespace std;

class LRUCache {
    size_t capacity;
    list<pair<int, string>> items;                                  // front = most recently used
    unordered_map<int, list<pair<int, string>>::iterator> index;     // key -> node in list
public:
    explicit LRUCache(size_t cap) : capacity(cap) {}

    optional<string> get(int key) {
        auto it = index.find(key);
        if (it == index.end()) return nullopt;
        items.splice(items.begin(), items, it->second);             // move to front, O(1)
        return it->second->second;
    }
    void put(int key, const string& value) {
        if (auto it = index.find(key); it != index.end()) {
            it->second->second = value;
            items.splice(items.begin(), items, it->second);
            return;
        }
        if (items.size() == capacity) {                             // evict least recently used
            cout << "    evict key " << items.back().first << "\n";
            index.erase(items.back().first);
            items.pop_back();
        }
        items.emplace_front(key, value);
        index[key] = items.begin();
    }
    void erase(int key) {
        if (auto it = index.find(key); it != index.end()) { items.erase(it->second); index.erase(it); }
    }
};

// Pretend database
unordered_map<int, string> db = {{1, "Aditya"}, {2, "Riya"}, {3, "Kabir"}, {4, "Meera"}};
int dbReads = 0;

// Cache-aside read path
string getUser(LRUCache& cache, int id) {
    if (auto v = cache.get(id)) { cout << "  get " << id << " -> HIT  " << *v << "\n"; return *v; }
    dbReads++;
    string v = db[id];
    cout << "  get " << id << " -> MISS " << v << " (loaded from DB)\n";
    cache.put(id, v);
    return v;
}
// Write path: update DB, then invalidate the cache key
void updateUser(LRUCache& cache, int id, const string& name) {
    db[id] = name;
    cache.erase(id);
    cout << "  update " << id << " -> DB written, cache key deleted\n";
}

int main() {
    LRUCache cache(3);
    for (int id : {1, 2, 1, 3, 4, 1, 2}) getUser(cache, id);   // key 2 then 3 get evicted along the way
    updateUser(cache, 1, "Aditya Tandon");
    getUser(cache, 1);
    cout << "DB reads: " << dbReads << " for 8 requests\n";
}
