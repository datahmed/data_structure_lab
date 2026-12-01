#include <iostream>
#include <string>
using namespace std;

class Book {
public:
    int bookId;
    string title;
    string author;
    bool filled;
    Book() {
        bookId = -1;
        filled = false;
    }
};

class library {
private:
    Book slots[10];
    int tableSize = 10;
public:
    int hashIt(int key) {
        return key % tableSize;
    }
    void addBook(int id, string t, string a) {
        int pos = hashIt(id);
        int count = 0;
        while (slots[pos].filled && count < tableSize) {
            cout << "Index " << pos << " already taken, moving on for book " << id << endl;
            pos = (pos + 1) % tableSize;
            count++;
        }
        if (count == tableSize) {
            cout << "No space left" << endl;
            return;
        }
        slots[pos].bookId = id;
        slots[pos].title = t;
        slots[pos].author = a;
        slots[pos].filled = true;
        cout << "Book " << id << " stored at " << pos << endl;
    }
    void show() {
        cout << endl << "Final Hash Table" << endl;
        for (int i = 0; i < tableSize; i++) {
            cout << "[" << i << "] ";
            if (slots[i].filled) {
                cout << slots[i].bookId << " | " << slots[i].title << " | " << slots[i].author;
            } else {
                cout << "empty";
            }
            cout << endl;
        }
    }
};

int main() {
    Library lib;
    lib.addBook(301, "Data Structures", "Mark Allen");
    lib.addBook(311, "C++ Programming", "Bjarne");
    lib.addBook(321, "Database Systems", "Elmasri");
    lib.addBook(305, "Computer Networks", "Tanenbaum");
    lib.addBook(315, "Operating Systems", "Galvin");
    lib.addBook(308, "Artificial Intelligence", "Russell");
    lib.show();
    return 0;
}
