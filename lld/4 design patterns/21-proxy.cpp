#include <iostream>
#include <memory>
#include <string>
using namespace std;

class Image {
public:
    virtual void display() = 0;
    virtual ~Image() = default;
};

class RealImage : public Image {
    string file;
public:
    explicit RealImage(string f) : file(std::move(f)) { cout << "  [disk] loading " << file << " (slow!)\n"; }
    void display() override { cout << "  displaying " << file << "\n"; }
};

// Virtual proxy: create the expensive object only when needed
class LazyImageProxy : public Image {
    string file;
    unique_ptr<RealImage> real;
public:
    explicit LazyImageProxy(string f) : file(std::move(f)) {}
    void display() override {
        if (!real) real = make_unique<RealImage>(file);
        real->display();
    }
};

// Protection proxy: check permissions before forwarding
class ProtectedImageProxy : public Image {
    unique_ptr<Image> inner; bool isPremium;
public:
    ProtectedImageProxy(unique_ptr<Image> img, bool premium) : inner(std::move(img)), isPremium(premium) {}
    void display() override {
        if (!isPremium) { cout << "  access denied: upgrade to premium\n"; return; }
        inner->display();
    }
};

int main() {
    cout << "Creating gallery (nothing loaded yet)\n";
    LazyImageProxy photo("beach_4k.png");
    cout << "First view:\n";  photo.display();
    cout << "Second view:\n"; photo.display();   // no reload

    cout << "Free user:\n";
    ProtectedImageProxy freeView(make_unique<LazyImageProxy>("premium.png"), false);
    freeView.display();
    cout << "Premium user:\n";
    ProtectedImageProxy paidView(make_unique<LazyImageProxy>("premium.png"), true);
    paidView.display();
}
