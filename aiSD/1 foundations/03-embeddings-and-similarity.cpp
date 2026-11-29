// Cosine similarity between toy embedding vectors (real ones have ~1024 dimensions).
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

double cosine(const vector<double>& a, const vector<double>& b) {
    double dot = 0, na = 0, nb = 0;
    for (size_t i = 0; i < a.size(); i++) { dot += a[i] * b[i]; na += a[i] * a[i]; nb += b[i] * b[i]; }
    return dot / (sqrt(na) * sqrt(nb));
}

int main() {
    // pretend dimensions: [account/login, food, travel, payments]
    vector<pair<string, vector<double>>> docs = {
        {"How do I reset my password?", {0.90, 0.00, 0.05, 0.10}},
        {"Forgot my login credentials", {0.85, 0.02, 0.00, 0.05}},
        {"Best biryani in Hyderabad",   {0.00, 0.95, 0.20, 0.00}},
        {"Refund for a failed UPI payment", {0.20, 0.00, 0.00, 0.95}},
    };
    vector<double> query = {0.80, 0.00, 0.00, 0.30};   // "can't sign in to my account"
    cout << "query: can't sign in to my account\n";
    for (auto& [text, vec] : docs) cout << "  " << cosine(query, vec) << "  " << text << "\n";
}
