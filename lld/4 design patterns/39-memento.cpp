#include <iostream>
#include <stack>
#include <string>
using namespace std;

class TextEditor;

class EditorSnapshot {            // Memento: opaque to everyone except TextEditor
    friend class TextEditor;
    string content;
    size_t cursor;
    EditorSnapshot(string c, size_t cur) : content(std::move(c)), cursor(cur) {}
};

class TextEditor {                // Originator
    string content;
    size_t cursor = 0;
public:
    void type(const string& text) { content.insert(cursor, text); cursor += text.size(); }
    EditorSnapshot save() const { return EditorSnapshot(content, cursor); }
    void restore(const EditorSnapshot& s) { content = s.content; cursor = s.cursor; }
    void show() const { cout << "  \"" << content << "\" (cursor " << cursor << ")\n"; }
};

class History {                   // Caretaker: stores snapshots, never reads them
    stack<EditorSnapshot> undoStack, redoStack;
    TextEditor& editor;
public:
    explicit History(TextEditor& e) : editor(e) {}
    void checkpoint() { undoStack.push(editor.save()); while (!redoStack.empty()) redoStack.pop(); }
    void undo() {
        if (undoStack.empty()) { cout << "  nothing to undo\n"; return; }
        redoStack.push(editor.save());
        editor.restore(undoStack.top()); undoStack.pop();
    }
    void redo() {
        if (redoStack.empty()) { cout << "  nothing to redo\n"; return; }
        undoStack.push(editor.save());
        editor.restore(redoStack.top()); redoStack.pop();
    }
};

int main() {
    TextEditor ed;
    History h(ed);

    h.checkpoint(); ed.type("Hello");
    h.checkpoint(); ed.type(" World");
    h.checkpoint(); ed.type("!!!");
    ed.show();

    cout << "undo:\n"; h.undo(); ed.show();
    cout << "undo:\n"; h.undo(); ed.show();
    cout << "redo:\n"; h.redo(); ed.show();
}
