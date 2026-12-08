#include <iostream>
#include <string>
using namespace std;

class BookNode {
public:
    int id;
    string title, author;
    BookNode* next;
    BookNode(int i, string t, string a) : id(i), title(t), author(a), next(NULL) {}
};

class BookTable {
    BookNode* arr[10];
public:
    BookTable() { for (int i = 0; i < 10; i++) arr[i] = NULL; }

    int hashFn(int id) { return id % 10; }

    void add(int id, string title, string author) {
        BookNode* n = new BookNode(id, title, author);
        int i = hashFn(id);
        n->next = arr[i];
        arr[i] = n;
    }

    BookNode* find(int id) {
        BookNode* t = arr[hashFn(id)];
        while (t && t->id != id) t = t->next;
        return t;
    }

    void remove(int id) {
        int i = hashFn(id);
        BookNode* cur = arr[i];
        BookNode* p = NULL;
        while (cur) {
            if (cur->id == id) {
                if (p) p->next = cur->next;
                else arr[i] = cur->next;
                delete cur;
                cout << "Book " << id << " removed" << endl;
                return;
            }
            p = cur;
            cur = cur->next;
        }
        cout << "Book " << id << " not found" << endl;
    }

    void update(int id, string title, string author) {
        BookNode* b = find(id);
        if (b == NULL) { cout << "Book " << id << " not found" << endl; return; }
        b->title = title;
        b->author = author;
        cout << "Book " << id << " updated" << endl;
    }

    void show() {
        for (int i = 0; i < 10; i++) {
            cout << i << " : ";
            BookNode* t = arr[i];
            if (t == NULL) cout << "-";
            while (t) {
                cout << t->id << "(" << t->title << ", " << t->author << ")";
                if (t->next) cout << " -> ";
                t = t->next;
            }
            cout << endl;
        }
    }

    void showIds() {
        for (int i = 0; i < 10; i++) {
            BookNode* t = arr[i];
            if (!t) continue;
            cout << "Index " << i << " has IDs: ";
            while (t) { cout << t->id << " "; t = t->next; }
            cout << endl;
        }
    }
};

int main() {
    cout << "===== TASK 2 : BOOKS =====" << endl;
    BookTable bt;
    bt.add(201, "C++ Basics", "Stroustrup");
    bt.add(211, "Data Structures", "Weiss");
    bt.add(221, "Algorithms", "Cormen");
    bt.add(202, "Databases", "Elmasri");
    bt.add(212, "Networks", "Tanenbaum");
    bt.add(222, "Operating Systems", "Silberschatz");
    bt.add(203, "Python Intro", "Lutz");

    cout << "\nBook IDs by hash index:" << endl;
    bt.showIds();
    cout << "\nHash table after insertion:" << endl;
    bt.show();

    cout << "\nSearch 212:" << endl;
    BookNode* b = bt.find(212);
    if (b) cout << b->id << " " << b->title << " by " << b->author << endl;

    cout << "\nAdd 213:" << endl;
    bt.add(213, "Discrete Math", "Rosen");
    bt.show();

    cout << "\nUpdate 211:" << endl;
    bt.update(211, "Data Structures in C++", "Mark Weiss");
    bt.show();

    cout << "\nDelete 221 and 500:" << endl;
    bt.remove(221);
    bt.remove(500);
    bt.show();

    return 0;
}
