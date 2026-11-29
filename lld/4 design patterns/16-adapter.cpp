#include <iostream>
#include <string>
using namespace std;

// What our app expects
class JsonReport {
public:
    virtual string getJson() = 0;
    virtual ~JsonReport() = default;
};

// Third-party class we cannot change (the adaptee)
class XmlDataProvider {
public:
    string getXml() { return "<user><name>Aditya</name><age>27</age></user>"; }
};

// Adapter: implements the target, translates calls to the adaptee
class XmlToJsonAdapter : public JsonReport {
    XmlDataProvider& provider;

    static string between(const string& s, const string& open, const string& close) {
        auto a = s.find(open) + open.size();
        return s.substr(a, s.find(close) - a);
    }
public:
    explicit XmlToJsonAdapter(XmlDataProvider& p) : provider(p) {}
    string getJson() override {
        string xml = provider.getXml();
        return "{\"name\": \"" + between(xml, "<name>", "</name>") +
               "\", \"age\": " + between(xml, "<age>", "</age>") + "}";
    }
};

// Client code only knows JsonReport
void printReport(JsonReport& r) { cout << "Report: " << r.getJson() << "\n"; }

int main() {
    XmlDataProvider legacy;
    XmlToJsonAdapter adapter(legacy);
    printReport(adapter);
}
