#include <cstring>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;

// Rule of 5: a class that owns a raw buffer
class Buffer {
    size_t size;
    char* data;
public:
    explicit Buffer(size_t n) : size(n), data(new char[n]) { memset(data, 'x', n); cout << "  construct " << n << "\n"; }
    ~Buffer() { delete[] data; }

    Buffer(const Buffer& o) : size(o.size), data(new char[o.size]) {               // deep copy
        memcpy(data, o.data, size); cout << "  COPY " << size << " bytes\n";
    }
    Buffer& operator=(const Buffer& o) {
        if (this != &o) { Buffer tmp(o); swap(tmp); }                               // copy-and-swap
        return *this;
    }
    Buffer(Buffer&& o) noexcept : size(o.size), data(o.data) {                      // steal
        o.size = 0; o.data = nullptr; cout << "  MOVE (pointer stolen)\n";
    }
    Buffer& operator=(Buffer&& o) noexcept {
        if (this != &o) { delete[] data; data = o.data; size = o.size; o.data = nullptr; o.size = 0; }
        return *this;
    }
    void swap(Buffer& o) noexcept { std::swap(size, o.size); std::swap(data, o.data); }
    size_t bytes() const { return size; }
};

// Rule of 0: members manage themselves, so no special members needed
struct Document {
    string title;
    vector<string> lines;
};

Buffer makeBuffer() { return Buffer(1024); }   // no copy: elided or moved

int main() {
    cout << "copy vs move:\n";
    Buffer a(1'000'000);
    Buffer b = a;                 // copy: 1 MB duplicated
    Buffer c = std::move(a);      // move: just a pointer
    cout << "  a now holds " << a.bytes() << " bytes, c holds " << c.bytes() << "\n";

    cout << "returning from a factory:\n";
    Buffer d = makeBuffer();

    cout << "vector growth uses noexcept moves:\n";
    vector<Buffer> v;
    v.reserve(1);
    v.push_back(Buffer(10));
    v.push_back(Buffer(20));      // reallocation moves the first element instead of copying

    Document doc{"Notes", {"line 1", "line 2"}};
    Document moved = std::move(doc);    // compiler-generated move
    cout << "rule of 0 document moved: '" << moved.title << "' with " << moved.lines.size() << " lines\n";
    (void)b; (void)d;
}
