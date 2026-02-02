#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

/* =======================
   Abstraction for elements
   ======================= */
class DocumentElement {
public:
    virtual string render() = 0;
    virtual ~DocumentElement() {}   // IMPORTANT
};

/* =======================
   Text Element
   ======================= */
class TextElement : public DocumentElement {
    string text;
public:
    TextElement(const string& text) : text(text) {}

    string render() override {
        return text;
    }
};

/* =======================
   Image Element
   ======================= */
class ImageElement : public DocumentElement {
    string imagePath;
public:
    ImageElement(const string& path) : imagePath(path) {}

    string render() override {
        return "[Image: " + imagePath + "]";
    }
};

/* =======================
   New Line Element
   ======================= */
class NewLineElement : public DocumentElement {
public:
    string render() override {
        return "\n";
    }
};

/* =======================
   Tab Space Element
   ======================= */
class TabSpaceElement : public DocumentElement {
public:
    string render() override {
        return "\t";
    }
};

/* =======================
   Document
   ======================= */
class Document {
    vector<DocumentElement*> elements;

public:
    void addElement(DocumentElement* element) {
        elements.push_back(element);
    }

    string render() {
        string result;
        for (auto element : elements) {
            result += element->render();
        }
        return result;
    }

    ~Document() {
        for (auto element : elements) {
            delete element;
        }
    }
};

/* =======================
   Persistence Abstraction
   ======================= */
class Persistence {
public:
    virtual void save(const string& data) = 0;
    virtual ~Persistence() {}
};

/* =======================
   File Storage
   ======================= */
class FileStorage : public Persistence {
public:
    void save(const string& data) override {
        ofstream file("document.txt");
        if (file.is_open()) {
            file << data;
            file.close();
            cout << "\nDocument saved to document.txt\n";
        } else {
            cout << "Error writing file\n";
        }
    }
};

/* =======================
   Document Editor
   ======================= */
class DocumentEditor {
    Document* document;
    Persistence* storage;

public:
    DocumentEditor(Document* doc, Persistence* store)
        : document(doc), storage(store) {}

    void addText(const string& text) {
        document->addElement(new TextElement(text));
    }

    void addImage(const string& path) {
        document->addElement(new ImageElement(path));
    }

    void addNewLine() {
        document->addElement(new NewLineElement());
    }

    void addTab() {
        document->addElement(new TabSpaceElement());
    }

    string renderDocument() {
        return document->render();
    }

    void saveDocument() {
        storage->save(renderDocument());
    }
};

/* =======================
   MAIN (Client Code)
   ======================= */
int main() {

    Document* document = new Document();
    Persistence* storage = new FileStorage();

    DocumentEditor editor(document, storage);

    editor.addText("Hello, world!");
    editor.addNewLine();
    editor.addText("This is a real-world document editor example.");
    editor.addNewLine();
    editor.addTab();
    editor.addText("Indented text after tab.");
    editor.addNewLine();
    editor.addImage("picture.jpg");

    cout << "\n----- Rendered Document -----\n";
    cout << editor.renderDocument() << endl;

    editor.saveDocument();

    delete document;
    delete storage;

    return 0;
}

