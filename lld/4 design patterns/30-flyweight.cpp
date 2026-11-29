#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

// Flyweight: intrinsic, shared, immutable state
class TreeType {
    string name, color, texture;   // imagine texture is megabytes of data
public:
    TreeType(string n, string c, string t) : name(std::move(n)), color(std::move(c)), texture(std::move(t)) {}
    void draw(int x, int y) const { cout << "  " << name << " (" << color << ") at (" << x << "," << y << ")\n"; }
};

// Factory: hands out shared flyweights
class TreeFactory {
    static unordered_map<string, unique_ptr<TreeType>> cache;
public:
    static const TreeType* get(const string& name, const string& color, const string& texture) {
        string key = name + "|" + color;
        auto it = cache.find(key);
        if (it == cache.end()) {
            cout << "  [creating TreeType " << key << "]\n";
            it = cache.emplace(key, make_unique<TreeType>(name, color, texture)).first;
        }
        return it->second.get();
    }
    static size_t count() { return cache.size(); }
};
unordered_map<string, unique_ptr<TreeType>> TreeFactory::cache;

// Context: extrinsic state (position) + pointer to the shared flyweight
struct Tree { int x, y; const TreeType* type; };

class Forest {
    vector<Tree> trees;
public:
    void plant(int x, int y, const string& name, const string& color) {
        trees.push_back({x, y, TreeFactory::get(name, color, "<10MB texture>")});
    }
    void draw(size_t limit) const {
        for (size_t i = 0; i < trees.size() && i < limit; i++) trees[i].type->draw(trees[i].x, trees[i].y);
    }
    size_t size() const { return trees.size(); }
};

int main() {
    Forest forest;
    const char* kinds[] = {"Oak", "Pine", "Birch"};
    const char* colors[] = {"green", "dark-green", "white"};
    for (int i = 0; i < 100000; i++) forest.plant(i % 500, i / 500, kinds[i % 3], colors[i % 3]);

    forest.draw(4);
    cout << forest.size() << " trees share only " << TreeFactory::count() << " TreeType objects\n";
}
