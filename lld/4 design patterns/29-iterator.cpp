#include <iostream>
#include <stack>
#include <string>
#include <vector>
using namespace std;

// ---------- Classic GoF iterator ----------
template <typename T>
class Iterator {
public:
    virtual bool hasNext() = 0;
    virtual T next() = 0;
    virtual ~Iterator() = default;
};

// Binary tree with an in-order iterator (uses an explicit stack, no recursion)
struct Node { int val; Node* left; Node* right; };

class InorderIterator : public Iterator<int> {
    stack<Node*> st;
    void pushLeft(Node* n) { while (n) { st.push(n); n = n->left; } }
public:
    explicit InorderIterator(Node* root) { pushLeft(root); }
    bool hasNext() override { return !st.empty(); }
    int next() override {
        Node* n = st.top(); st.pop();
        pushLeft(n->right);
        return n->val;
    }
};

// ---------- STL-style iterator: works with range-based for ----------
class Playlist {
    vector<string> songs;
public:
    void add(const string& s) { songs.push_back(s); }
    auto begin() const { return songs.begin(); }   // hide storage, expose traversal
    auto end() const { return songs.end(); }
};

int main() {
    //        4
    //      2   6
    //     1 3 5 7
    Node n1{1, nullptr, nullptr}, n3{3, nullptr, nullptr}, n5{5, nullptr, nullptr}, n7{7, nullptr, nullptr};
    Node n2{2, &n1, &n3}, n6{6, &n5, &n7}, n4{4, &n2, &n6};

    InorderIterator it(&n4);
    cout << "Tree in-order: ";
    while (it.hasNext()) cout << it.next() << " ";
    cout << "\n";

    Playlist p;
    p.add("Kesariya"); p.add("Tum Hi Ho"); p.add("Apna Bana Le");
    cout << "Playlist: ";
    for (const auto& song : p) cout << song << " | ";
    cout << "\n";
}
