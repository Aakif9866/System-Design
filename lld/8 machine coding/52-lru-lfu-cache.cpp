#include <iostream>
#include <list>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
using namespace std;

template <typename K, typename V>
class Cache {
public:
    virtual optional<V> get(const K& k) = 0;
    virtual void put(const K& k, const V& v) = 0;
    virtual ~Cache() = default;
};

template <typename K, typename V>
class LruCache : public Cache<K, V> {
    size_t cap;
    list<pair<K, V>> items;
    unordered_map<K, typename list<pair<K, V>>::iterator> index;
public:
    explicit LruCache(size_t c) : cap(c) {}
    optional<V> get(const K& k) override {
        auto it = index.find(k);
        if (it == index.end()) return nullopt;
        items.splice(items.begin(), items, it->second);
        return it->second->second;
    }
    void put(const K& k, const V& v) override {
        if (auto it = index.find(k); it != index.end()) { it->second->second = v; items.splice(items.begin(), items, it->second); return; }
        if (items.size() == cap) { cout << "    LRU evicts " << items.back().first << "\n"; index.erase(items.back().first); items.pop_back(); }
        items.emplace_front(k, v);
        index[k] = items.begin();
    }
};

template <typename K, typename V>
class LfuCache : public Cache<K, V> {
    struct Entry { V value; int freq; typename list<K>::iterator pos; };
    size_t cap;
    int minFreq = 0;
    unordered_map<K, Entry> entries;
    unordered_map<int, list<K>> buckets;            // freq -> keys, most recent at front
    void touch(const K& k) {
        Entry& e = entries[k];
        buckets[e.freq].erase(e.pos);
        if (buckets[e.freq].empty() && minFreq == e.freq) minFreq++;
        e.freq++;
        buckets[e.freq].push_front(k);
        e.pos = buckets[e.freq].begin();
    }
public:
    explicit LfuCache(size_t c) : cap(c) {}
    optional<V> get(const K& k) override {
        if (!entries.count(k)) return nullopt;
        touch(k);
        return entries[k].value;
    }
    void put(const K& k, const V& v) override {
        if (entries.count(k)) { entries[k].value = v; touch(k); return; }
        if (entries.size() == cap) {
            K victim = buckets[minFreq].back();     // least frequent, then least recent
            cout << "    LFU evicts " << victim << " (freq " << entries[victim].freq << ")\n";
            buckets[minFreq].pop_back();
            entries.erase(victim);
        }
        buckets[1].push_front(k);
        entries[k] = {v, 1, buckets[1].begin()};
        minFreq = 1;
    }
};

unique_ptr<Cache<string, int>> makeCache(const string& policy, size_t cap) {   // simple factory
    if (policy == "lfu") return make_unique<LfuCache<string, int>>(cap);
    return make_unique<LruCache<string, int>>(cap);
}

int main() {
    for (string policy : {"lru", "lfu"}) {
        cout << policy << ":\n";
        auto c = makeCache(policy, 2);
        c->put("A", 1); c->put("B", 2);
        c->get("A"); c->get("A"); c->get("B");    // A used 3x total, B 2x, B most recent
        c->put("C", 3);                            // LRU evicts A (least recent); LFU evicts B (least frequent)
        cout << "  A " << (c->get("A") ? "present" : "missing") << ", B " << (c->get("B") ? "present" : "missing") << "\n";
    }
}
