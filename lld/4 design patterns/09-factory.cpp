#include <iostream>
#include <memory>
#include <string>
using namespace std;

// ---------- Products ----------
class Burger { public: virtual void prepare() = 0; virtual ~Burger() = default; };
class BasicBurger  : public Burger { public: void prepare() override { cout << "Basic burger: bun, patty, ketchup\n"; } };
class CheeseBurger : public Burger { public: void prepare() override { cout << "Cheese burger: + cheese slice\n"; } };
class BasicWheatBurger  : public Burger { public: void prepare() override { cout << "Wheat basic burger\n"; } };
class CheeseWheatBurger : public Burger { public: void prepare() override { cout << "Wheat cheese burger\n"; } };

class GarlicBread { public: virtual void prepare() = 0; virtual ~GarlicBread() = default; };
class CheesyGarlicBread : public GarlicBread { public: void prepare() override { cout << "Cheesy garlic bread\n"; } };
class WheatGarlicBread  : public GarlicBread { public: void prepare() override { cout << "Wheat garlic bread\n"; } };

// ---------- 1) Simple Factory ----------
class SimpleBurgerFactory {
public:
    static unique_ptr<Burger> create(const string& type) {
        if (type == "basic") return make_unique<BasicBurger>();
        if (type == "cheese") return make_unique<CheeseBurger>();
        return nullptr;
    }
};

// ---------- 2) Factory Method ----------
class BurgerShop {
public:
    virtual unique_ptr<Burger> createBurger(const string& type) = 0;  // the factory method
    void order(const string& type) {                                  // shared workflow
        auto b = createBurger(type);
        if (b) b->prepare(); else cout << "Unknown burger\n";
    }
    virtual ~BurgerShop() = default;
};
class SinghBurgerShop : public BurgerShop {
public:
    unique_ptr<Burger> createBurger(const string& t) override {
        if (t == "basic") return make_unique<BasicBurger>();
        if (t == "cheese") return make_unique<CheeseBurger>();
        return nullptr;
    }
};
class KingBurgerShop : public BurgerShop {
public:
    unique_ptr<Burger> createBurger(const string& t) override {
        if (t == "basic") return make_unique<BasicWheatBurger>();
        if (t == "cheese") return make_unique<CheeseWheatBurger>();
        return nullptr;
    }
};

// ---------- 3) Abstract Factory ----------
class MealFactory {
public:
    virtual unique_ptr<Burger> createBurger() = 0;
    virtual unique_ptr<GarlicBread> createGarlicBread() = 0;
    virtual ~MealFactory() = default;
};
class SinghFactory : public MealFactory {
public:
    unique_ptr<Burger> createBurger() override { return make_unique<CheeseBurger>(); }
    unique_ptr<GarlicBread> createGarlicBread() override { return make_unique<CheesyGarlicBread>(); }
};
class KingFactory : public MealFactory {
public:
    unique_ptr<Burger> createBurger() override { return make_unique<CheeseWheatBurger>(); }
    unique_ptr<GarlicBread> createGarlicBread() override { return make_unique<WheatGarlicBread>(); }
};

void serveMeal(MealFactory& f) {  // always gets a matching pair
    f.createBurger()->prepare();
    f.createGarlicBread()->prepare();
}

int main() {
    cout << "== Simple ==\n";
    SimpleBurgerFactory::create("cheese")->prepare();

    cout << "== Factory Method ==\n";
    SinghBurgerShop singh; KingBurgerShop king;
    singh.order("basic");
    king.order("basic");

    cout << "== Abstract Factory ==\n";
    SinghFactory sf; KingFactory kf;
    serveMeal(sf);
    serveMeal(kf);
}
