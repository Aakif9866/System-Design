// Lecture 1: the "no design" version of a tiny food-ordering app.
// It works, but every new feature means editing this one class.
// Keep this file in mind — later lectures split it into clean pieces.
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class FoodApp {  // does EVERYTHING: menu, cart, pricing, payment, notification
    vector<pair<string, double>> cart;

public:
    void addItem(const string& name, double price) { cart.push_back({name, price}); }

    double total() {
        double sum = 0;
        for (auto& item : cart) sum += item.second;
        if (sum > 500) sum *= 0.9;  // discount rule hard-coded here
        return sum;
    }

    void pay(const string& method) {
        // new payment method? edit this if-else chain again...
        if (method == "upi") cout << "Paid " << total() << " via UPI\n";
        else if (method == "card") cout << "Paid " << total() << " via Card\n";
        else cout << "Unknown method\n";
        cout << "SMS: your order is confirmed\n";  // notification mixed in too
    }
};

int main() {
    FoodApp app;
    app.addItem("Paneer Tikka", 320);
    app.addItem("Butter Naan", 240);
    app.pay("upi");
}
