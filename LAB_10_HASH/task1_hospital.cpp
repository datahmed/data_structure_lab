#include <iostream>
#include <string>
using namespace std;

class Patient {
public:
    int id;
    string name;
    string disease;
    bool used;
    Patient() {
        id = 0;
        name = "";
        disease = "";
        used = false;
    }
};

class HashTable {
    Patient table[10];
    int size;
public:
    HashTable() {
        size = 10;
    }
    int hashFunc(int id) {
        return id % size;
    }
    void insert(int id, string name, string disease) {
        int idx = hashFunc(id);
        int start = idx;
        while (table[idx].used) {
            cout << "Collision at index " << idx << " for ID " << id << endl;
            idx = (idx + 1) % size;
            if (idx == start) {
                cout << "Table is full" << endl;
                return;
            }
        }
        table[idx].id = id;
        table[idx].name = name;
        table[idx].disease = disease;
        table[idx].used = true;
        cout << "Inserted " << name << " at index " << idx << endl;
    }
    void display() {
        cout << endl << "Index\tID\tName\tDisease" << endl;
        for (int i = 0; i < size; i++) {
            cout << i << "\t";
            if (table[i].used)
                cout << table[i].id << "\t" << table[i].name << "\t" << table[i].disease << endl;
            else
                cout << "-\t-\t-" << endl;
        }
    }
};

int main() {
    HashTable h;
    h.insert(201, "Ahmed", "Fever");
    h.insert(211, "Sara", "Flu");
    h.insert(221, "Ali", "Diabetes");
    h.insert(205, "Hassan", "Allergy");
    h.insert(215, "Ayesha", "Asthma");
    h.insert(208, "Bilal", "Fever");
    h.display();
    return 0;
}
