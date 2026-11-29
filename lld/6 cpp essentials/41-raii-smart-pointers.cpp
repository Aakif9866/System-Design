#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

// Our own RAII wrapper: "opens" in the constructor, "closes" in the destructor
class FileHandle {
    string name;
public:
    explicit FileHandle(string n) : name(std::move(n)) { cout << "  open " << name << "\n"; }
    ~FileHandle() { cout << "  close " << name << "\n"; }
    FileHandle(const FileHandle&) = delete;              // a handle must not be copied
    FileHandle& operator=(const FileHandle&) = delete;
    void write(const string& s) { cout << "  write '" << s << "' to " << name << "\n"; }
};

struct Node {
    string name;
    shared_ptr<Node> child;        // owns the child
    weak_ptr<Node> parent;         // observes the parent -> no cycle
    explicit Node(string n) : name(std::move(n)) {}
    ~Node() { cout << "  free node " << name << "\n"; }
};

void riskyWork() {
    FileHandle f("report.txt");
    f.write("half done");
    throw runtime_error("disk full");   // f is still closed by its destructor
}

int main() {
    cout << "1) RAII survives exceptions\n";
    try { riskyWork(); } catch (const exception& e) { cout << "  caught: " << e.what() << "\n"; }

    cout << "2) unique_ptr: single owner, ownership moves\n";
    auto a = make_unique<FileHandle>("a.log");
    vector<unique_ptr<FileHandle>> owners;
    owners.push_back(std::move(a));       // a is now empty; the vector owns it
    cout << "  a is " << (a ? "set" : "empty") << "\n";

    cout << "3) shared_ptr + weak_ptr\n";
    {
        auto parent = make_shared<Node>("parent");
        parent->child = make_shared<Node>("child");
        parent->child->parent = parent;   // weak: does not bump the count
        cout << "  parent use_count = " << parent.use_count() << "\n";
        if (auto p = parent->child->parent.lock()) cout << "  child sees " << p->name << "\n";
    }                                      // both freed here; a shared_ptr cycle would leak them
    cout << "end of main\n";
}
