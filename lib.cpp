#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>    
#include <fstream>   

using namespace std;

class Item {
protected:
    string title;
public:
    Item(string t = "Untitled") : title(t) {}

    virtual void display() const {
        cout << title;
    }

    string getTitle() const { return title; }

    virtual ~Item() {}
};

class Book : public Item {
private:
    int pages;
    int isbn;
    string author;
    int yearPublished;
public:
    Book(string t = "Untitled", int p = 0, int i = 0, string a = "Unknown", int y = 0)
        : Item(t), pages(p), isbn(i), author(a), yearPublished(y) {
    }

    void display() const override {
        Item::display();
        cout << ", Author: " << author
            << ", ISBN: " << isbn
            << ", Pages: " << pages
            << ", Year: " << yearPublished << "\n";
    }

    friend ostream& operator<<(ostream& os, const Book& b) {
        os << b.title << ", Author: " << b.author
            << ", ISBN: " << b.isbn
            << ", Pages: " << b.pages
            << ", Year: " << b.yearPublished;
        return os;
    }
};


class Librarian {
private:
    string name;
    int employeeId;
public:
    Librarian(string n = "Unnamed", int id = 0) : name(n), employeeId(id) {}

    void display() const {
        cout << "Librarian: " << name << ", ID: " << employeeId << "\n";
    }

    friend ostream& operator<<(ostream& os, const Librarian& lib) {
        os << "Librarian: " << lib.name << ", ID: " << lib.employeeId;
        return os;
    }

    void setName(string n) { name = n; }
    void setId(int id) { employeeId = id; }
};

template <typename T>
void printDetails(const T& item) {
    item.display();
}

class Library {
private:
    vector<Book> books; 
    Librarian librarian;
public:
    Library(int s, Librarian lib) : librarian(lib) {
        books.resize(s);
    }

    ~Library() {
        cout << "Library memory handled by vector automatically. Releasing library resources...\n";
    }

    int getSize() const { return books.size(); }

    void showLibrarian() const {
        librarian.display();
    }

    Book& operator[](int index) {
        if (index < 0 || index >= books.size()) {
            throw out_of_range("Invalid book index!");
        }
        return books[index]; 
    }

    void saveToFile(const string& filename) const {
        ofstream outFile(filename);
        if (!outFile) {
            throw runtime_error("Could not open file for writing!");
        }

        outFile << "--- Library Data ---\n";
        outFile << librarian << "\n"; 
        outFile << "Books:\n";
        for (const auto& book : books) { 
            outFile << book << "\n";
        }

        outFile.close();
        cout << "Library successfully saved to '" << filename << "'.\n";
    }
};

int main() {
    int numBooks;
    cout << "Enter number of books in the library: ";
    cin >> numBooks;
    cin.ignore();

    string libName;
    cout << "Enter librarian name: ";
    getline(cin, libName);

    int libId;
    cout << "Enter librarian ID: ";
    cin >> libId;
    cin.ignore();

    Librarian librarian(libName, libId);
    Library library(numBooks, librarian);

    cout << "\nEnter book details:\n";
    for (int i = 0; i < numBooks; ++i) {
        string title, author;
        int pages, isbn, year;

        cout << "Book " << (i + 1) << " Title: ";
        getline(cin, title);
        cout << "Author: ";
        getline(cin, author);
        cout << "Pages: ";
        cin >> pages;
        cout << "ISBN: ";
        cin >> isbn;
        cout << "Year Published: ";
        cin >> year;
        cin.ignore();

        library[i] = Book(title, pages, isbn, author, year);
    }

    cout << "\nLibrary Info\n";
    library.showLibrarian();
    cout << "Library Contents\n";

    for (int i = 0; i < numBooks; ++i) {
        printDetails(library[i]);
    }

    cout << "\nAttempting to save library data to file...\n";
    try {
        library.saveToFile("library_database.txt");
    }
    catch (const exception& e) {
        cout << "File Processing Exception: " << e.what() << "\n";
    }

    int invalidIndex;
    cout << "\nEnter an invalid index to test exception handling: ";
    cin >> invalidIndex;

    cout << "Attempting to access invalid index:\n";
    try {
        printDetails(library[invalidIndex]);
    }
    catch (const out_of_range& e) {
        cout << "Exception caught: " << e.what() << "\n";
    }

    return 0;
}