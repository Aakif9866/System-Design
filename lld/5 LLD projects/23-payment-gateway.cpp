#include <iostream>
#include <memory>
#include <random>
#include <string>
using namespace std;

struct PaymentRequest { string sender, receiver; double amount; string currency; };

// ---------- Strategy: banking systems ----------
class BankingSystem { public: virtual bool processPayment(double amt) = 0; virtual ~BankingSystem() = default; };
class PaytmBankingSystem : public BankingSystem {
public:
    bool processPayment(double amt) override { cout << "    [Paytm bank] processing Rs " << amt << "\n"; return true; }
};
class RazorpayBankingSystem : public BankingSystem {
    mt19937 rng{7};
public:
    bool processPayment(double amt) override {           // flaky: fails sometimes
        bool ok = uniform_int_distribution<int>(0, 99)(rng) < 40;
        cout << "    [Razorpay bank] processing Rs " << amt << (ok ? " -> success" : " -> FAILED") << "\n";
        return ok;
    }
};

// ---------- Template Method: fixed flow ----------
class PaymentGateway {
protected:
    unique_ptr<BankingSystem> bank;
public:
    explicit PaymentGateway(unique_ptr<BankingSystem> b = nullptr) : bank(std::move(b)) {}
    virtual bool processPayment(const PaymentRequest& r) {     // template
        if (!validate(r)) { cout << "    validation failed\n"; return false; }
        if (!initiate(r)) return false;
        return confirm(r);
    }
    virtual ~PaymentGateway() = default;
protected:
    virtual bool validate(const PaymentRequest& r) = 0;
    virtual bool initiate(const PaymentRequest& r) = 0;
    virtual bool confirm(const PaymentRequest& r) = 0;
};

class PaytmGateway : public PaymentGateway {
public:
    PaytmGateway() : PaymentGateway(make_unique<PaytmBankingSystem>()) {}
protected:
    bool validate(const PaymentRequest& r) override { return r.amount > 0 && r.currency == "INR"; }
    bool initiate(const PaymentRequest& r) override { return bank->processPayment(r.amount); }
    bool confirm(const PaymentRequest& r) override { cout << "    Paytm confirmed for " << r.sender << "\n"; return true; }
};
class RazorpayGateway : public PaymentGateway {
public:
    RazorpayGateway() : PaymentGateway(make_unique<RazorpayBankingSystem>()) {}
protected:
    bool validate(const PaymentRequest& r) override { return r.amount > 0; }
    bool initiate(const PaymentRequest& r) override { return bank->processPayment(r.amount); }
    bool confirm(const PaymentRequest& r) override { cout << "    Razorpay confirmed for " << r.sender << "\n"; return true; }
};

// ---------- Proxy: adds retry around any gateway ----------
class PaymentGatewayProxy : public PaymentGateway {
    unique_ptr<PaymentGateway> real; int retries;
public:
    PaymentGatewayProxy(unique_ptr<PaymentGateway> g, int r) : real(std::move(g)), retries(r) {}
    bool processPayment(const PaymentRequest& r) override {
        for (int attempt = 1; attempt <= retries; attempt++) {
            cout << "  attempt " << attempt << "\n";
            if (real->processPayment(r)) return true;
        }
        return false;
    }
protected:
    bool validate(const PaymentRequest&) override { return true; }
    bool initiate(const PaymentRequest&) override { return true; }
    bool confirm(const PaymentRequest&) override { return true; }
};

// ---------- Factory + Singleton controller ----------
enum class GatewayType { Paytm, Razorpay };
class GatewayFactory {
public:
    static unique_ptr<PaymentGateway> create(GatewayType t) {
        if (t == GatewayType::Paytm) return make_unique<PaymentGatewayProxy>(make_unique<PaytmGateway>(), 1);
        return make_unique<PaymentGatewayProxy>(make_unique<RazorpayGateway>(), 5);
    }
};
class PaymentController {
    PaymentController() = default;
public:
    static PaymentController& get() { static PaymentController c; return c; }
    void handle(GatewayType t, const PaymentRequest& r) {
        auto gw = GatewayFactory::create(t);
        cout << (gw->processPayment(r) ? "  => PAYMENT SUCCESS\n" : "  => PAYMENT FAILED after retries\n");
    }
};

int main() {
    cout << "Paytm:\n";
    PaymentController::get().handle(GatewayType::Paytm, {"Aditya", "Shop", 1000, "INR"});
    cout << "Razorpay (flaky, 5 retries):\n";
    PaymentController::get().handle(GatewayType::Razorpay, {"Shubham", "Shop", 500, "INR"});
}
