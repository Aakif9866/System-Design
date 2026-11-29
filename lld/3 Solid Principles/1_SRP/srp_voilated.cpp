#include <bits/stdc++.h>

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
    void printTotal()
    {
        int total = 0;
        for (auto p : products)
        {
            total += p->price;
        }
        cout << "total price : " << total << nl;
    }

    // from here on it does things beyond the requirement of
    // shoppingcart
    void printInvoice()
    {
        for (auto it : products)
        {
            cout << it->name << " price:  " << it->price << nl;
        }
    }

    void saveToDatabase()
    {
        cout << "saving to DB " << nl;
    }
};

int main()
{

    ShoppingCart *cart = new ShoppingCart();

    cart->addProduct(new Product("Laptop", 50000));
    cart->addProduct(new Product("Mouse", 2000));

    cart->printInvoice();
    cart->saveToDatabase();

    return 0;
}