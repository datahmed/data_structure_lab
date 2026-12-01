#include <iostream>
#include <string>
using namespace std;

class Registration {
public:
    int regId;
    string student;
    string course;
};

class RegTable {
    Registration *arr[10];
    int n;
public:
    RegTable() {
        n = 10;
        for (int i = 0; i < n; i++)
            arr[i] = NULL;
    }
    int hash(int k) {
        return k % n;
    }
    void insertRecord(int id, string s, string c) {
        int i = hash(id);
        int tries = 0;
        while (arr[i] != NULL && tries < n) {
            cout << "collision for " << id << " at " << i << endl;
            i++;
            if (i == n) i = 0;
            tries++;
        }
        if (tries >= n) {
            cout << "table full" << endl;
            return;
        }
        arr[i] = new Registration;
        arr[i]->regId = id;
        arr[i]->student = s;
        arr[i]->course = c;
        cout << s << " placed at index " << i << endl;
    }
    void print() {
        cout << endl;
        cout << "Index  RegID  Student  Course" << endl;
        for (int i = 0; i < n; i++) {
            if (arr[i] != NULL)
                cout << i << "      " << arr[i]->regId << "    " << arr[i]->student << "    " << arr[i]->course << endl;
            else
                cout << i << "      ---" << endl;
        }
    }
    ~RegTable() {
        for (int i = 0; i < n; i++)
            delete arr[i];
    }
};

int main() {
    RegTable t;
    t.insertRecord(401, "Usman", "CS101");
    t.insertRecord(411, "Fatima", "AI201");
    t.insertRecord(421, "Hamza", "SE301");
    t.insertRecord(406, "Zain", "CS102");
    t.insertRecord(416, "Maryam", "AI202");
    t.insertRecord(426, "Hassan", "SE302");
    t.insertRecord(408, "Ayesha", "CS103");
    t.print();
    return 0;
}
