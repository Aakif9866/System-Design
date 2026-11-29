// SRP + OCP applied to a shopping cart.
#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

struct Product { string name; double price; };

// SRP: the cart only manages products
class ShoppingCart {
    vector<Product> products;
public:
    void add(const Product& p) { products.push_back(p); }
    const vector<Product>& items() const { return products; }
    double total() const {
        double t = 0;
        for (auto& p : products) t += p.price;
        return t;
    }
};

// SRP: printing is a separate responsibility
class InvoicePrinter {
public:
    void print(const ShoppingCart& cart) {
        cout << "---- Invoice ----\n";
        for (auto& p : cart.items()) cout << p.name << "  Rs " << p.price << "\n";
        cout << "Total: Rs " << cart.total() << "\n";
    }
};

// OCP: storage is an abstraction; new databases are new classes
class Persistence {
public:
    virtual void save(const ShoppingCart& cart) = 0;
    virtual ~Persistence() = default;
};
class SQLPersistence : public Persistence {
public:
    void save(const ShoppingCart& c) override { cout << "Saved " << c.items().size() << " items to SQL\n"; }
};
class MongoPersistence : public Persistence {
public:
    void save(const ShoppingCart& c) override { cout << "Saved " << c.items().size() << " items to MongoDB\n"; }
};
class FilePersistence : public Persistence {  // added later, nothing else changed
public:
    void save(const ShoppingCart& c) override { cout << "Saved " << c.items().size() << " items to cart.txt\n"; }
};

int main() {
    ShoppingCart cart;
    cart.add({"Laptop", 50000});
    cart.add({"Mouse", 800});

    InvoicePrinter().print(cart);

    vector<unique_ptr<Persistence>> stores;
    stores.push_back(make_unique<SQLPersistence>());
    stores.push_back(make_unique<MongoPersistence>());
    stores.push_back(make_unique<FilePersistence>());
    for (auto& s : stores) s->save(cart);
}
