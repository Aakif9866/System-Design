#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class FileSystemItem {
public:
    virtual int getSize() const = 0;
    virtual void ls(int indent = 0) const = 0;
    virtual string getName() const = 0;
    virtual ~FileSystemItem() = default;
};

class File : public FileSystemItem {           // leaf
    string name; int size;
public:
    File(string n, int s) : name(std::move(n)), size(s) {}
    int getSize() const override { return size; }
    string getName() const override { return name; }
    void ls(int indent) const override { cout << string(indent, ' ') << "- " << name << " (" << size << " KB)\n"; }
};

class Folder : public FileSystemItem {         // composite
    string name;
    vector<unique_ptr<FileSystemItem>> children;
public:
    explicit Folder(string n) : name(std::move(n)) {}
    Folder& add(unique_ptr<FileSystemItem> item) { children.push_back(std::move(item)); return *this; }

    int getSize() const override {
        int total = 0;
        for (auto& c : children) total += c->getSize();   // recursion via the interface
        return total;
    }
    string getName() const override { return name; }
    void ls(int indent) const override {
        cout << string(indent, ' ') << "+ " << name << "/ (" << getSize() << " KB)\n";
        for (auto& c : children) c->ls(indent + 2);
    }
};

int main() {
    auto src = make_unique<Folder>("src");
    src->add(make_unique<File>("main.cpp", 4)).add(make_unique<File>("utils.cpp", 2));

    auto assets = make_unique<Folder>("assets");
    assets->add(make_unique<File>("logo.png", 120));

    Folder root("project");
    root.add(std::move(src)).add(std::move(assets)).add(make_unique<File>("README.md", 1));

    root.ls(0);
    cout << "Total size: " << root.getSize() << " KB\n";
}
