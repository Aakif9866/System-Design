// single responsibility principle (SRP) states that a class should have only one reason to change. In other words, a class should have only one job or responsibility. This principle helps to keep the code clean, maintainable, and easier to understand.
#include <bits/stdc++.h>

// just improve the same code so that it satisfies SRP

using namespace std;
#define nl "\n"

class Product
{

public:
    string name;
    double price;

    Product(string name, double price)
    {
        this->name = name;
        this->price = price;
    }
};

class ShoppingCart
{
private:
    vector<Product *> products;

public:
    void addProduct(Product *p)
    {
        products.push_back(p);
    }

    vector<Product *> &getProducts()
    {
        return products;
    }

    // now this is a part of shopping cart
    int printTotal()
    {
        int total = 0;
        for (auto p : products)
        {
            total += p->price;
        }
        // cout << "total price : " << total << nl;
        return total;
    }
};

// for printinvoice
// and save to db we will create new classes as it belongs to different set of
// responsibilities

// create new classes that will just use the previouly created cart object
// into something new

class ShoppingCartPrinter
{
private:
    ShoppingCart *cart;

public:
    ShoppingCartPrinter(ShoppingCart *cart)
    {
        this->cart = cart;
    }

    void printInvoice()
    {
        cout << "Shopping Cart Invoice:\n";
        for (auto p : cart->getProducts())
        {
            cout << p->name << " - Rs " << p->price << endl;
        }
        cout << "Total: Rs " << cart->printTotal() << endl;
    }
};

// 3. ShoppingCartStorage: Only responsible for saving cart to DB
class ShoppingCartStorage
{
private:
    ShoppingCart *cart;

public:
    ShoppingCartStorage(ShoppingCart *cart)
    {
        this->cart = cart;
    }

    void saveToDatabase()
    {
        cout << "Saving shopping cart to database..." << endl;
    }
};

int main()
{

    ShoppingCart *cart = new ShoppingCart();

    cart->addProduct(new Product("Laptop", 50000));
    cart->addProduct(new Product("Mouse", 2000));

    ShoppingCartPrinter *printer = new ShoppingCartPrinter(cart);
    printer->printInvoice();

    ShoppingCartStorage *db = new ShoppingCartStorage(cart);
    db->saveToDatabase();
}