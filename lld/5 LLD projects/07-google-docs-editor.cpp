#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

// ---------- Elements (OCP: add new ones freely) ----------
class DocumentElement {
public:
    virtual string render() const = 0;
    virtual ~DocumentElement() = default;
};
class TextElement : public DocumentElement {
    string text;
public:
    explicit TextElement(string t) : text(std::move(t)) {}
    string render() const override { return text; }
};
class ImageElement : public DocumentElement {
    string path;
public:
    explicit ImageElement(string p) : path(std::move(p)) {}
    string render() const override { return "[Image: " + path + "]"; }
};
class NewLineElement : public DocumentElement { public: string render() const override { return "\n"; } };
class TabElement : public DocumentElement { public: string render() const override { return "\t"; } };

// ---------- Document (SRP: holds content only) ----------
class Document {
    vector<unique_ptr<DocumentElement>> elements;
public:
    void add(unique_ptr<DocumentElement> e) { elements.push_back(std::move(e)); }
    string render() const {
        string out;
        for (auto& e : elements) out += e->render();
        return out;
    }
};

// ---------- Persistence (DIP: editor depends on this interface) ----------
class Persistence {
public:
    virtual void save(const string& data) = 0;
    virtual ~Persistence() = default;
};
class FileStorage : public Persistence {
public:
    void save(const string& data) override { cout << "[FileStorage] saved " << data.size() << " chars to document.txt\n"; }
};
class DBStorage : public Persistence {
public:
    void save(const string& data) override { cout << "[DBStorage] INSERT doc (" << data.size() << " chars)\n"; }
};

// ---------- Editor: the client-facing API ----------
class DocumentEditor {
    Document doc;
    Persistence& storage;
    string cache; bool dirty = true;
public:
    explicit DocumentEditor(Persistence& s) : storage(s) {}
    DocumentEditor& addText(const string& t) { doc.add(make_unique<TextElement>(t)); dirty = true; return *this; }
    DocumentEditor& addImage(const string& p) { doc.add(make_unique<ImageElement>(p)); dirty = true; return *this; }
    DocumentEditor& newLine() { doc.add(make_unique<NewLineElement>()); dirty = true; return *this; }
    DocumentEditor& tab() { doc.add(make_unique<TabElement>()); dirty = true; return *this; }

    const string& render() {
        if (dirty) { cache = doc.render(); dirty = false; }   // render once, reuse until edited
        return cache;
    }
    void save() { storage.save(render()); }
};

int main() {
    FileStorage file;
    DocumentEditor editor(file);
    editor.addText("Hello, LLD!").newLine()
          .tab().addText("Designing Google Docs in C++").newLine()
          .addImage("architecture.png");

    cout << editor.render() << "\n";
    editor.save();

    DBStorage db;
    DocumentEditor cloud(db);
    cloud.addText("Saved to the cloud");
    cloud.save();
}
