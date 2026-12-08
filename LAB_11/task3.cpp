#include <iostream>
#include <string>
using namespace std;

struct Emp {
    int id;
    string name;
    double salary;
    Emp* next;
};

class EmployeeTable {
    Emp* slots[10];
    int hash(int k) { return k % 10; }
public:
    EmployeeTable() {
        for (int i = 0; i < 10; i++) slots[i] = nullptr;
    }

    void insertEmp(int id, string name, double salary) {
        Emp* e = new Emp;
        e->id = id; e->name = name; e->salary = salary;
        e->next = nullptr;
        int h = hash(id);
        if (!slots[h]) slots[h] = e;
        else {
            Emp* t = slots[h];
            while (t->next) t = t->next;
            t->next = e;
        }
    }

    void searchEmp(int id) {
        Emp* t = slots[hash(id)];
        while (t) {
            if (t->id == id) {
                cout << "Found -> " << t->id << " " << t->name << " " << t->salary << endl;
                return;
            }
            t = t->next;
        }
        cout << "Employee " << id << " not found" << endl;
    }

    void deleteEmp(int id) {
        int h = hash(id);
        Emp* t = slots[h];
        Emp* p = nullptr;
        while (t) {
            if (t->id == id) {
                if (p == nullptr) slots[h] = t->next;
                else p->next = t->next;
                delete t;
                cout << "Employee " << id << " deleted" << endl;
                return;
            }
            p = t;
            t = t->next;
        }
        cout << "Employee " << id << " not found, cant delete" << endl;
    }

    void updateEmp(int id, string name, double salary) {
        Emp* t = slots[hash(id)];
        while (t) {
            if (t->id == id) {
                t->name = name;
                t->salary = salary;
                cout << "Employee " << id << " updated" << endl;
                return;
            }
            t = t->next;
        }
        cout << "Employee " << id << " not found" << endl;
    }

    void showAll() {
        cout << "All employees:" << endl;
        for (int i = 0; i < 10; i++) {
            Emp* t = slots[i];
            while (t) {
                cout << t->id << " " << t->name << " " << t->salary << endl;
                t = t->next;
            }
        }
    }

    void showTable() {
        cout << "Hash table:" << endl;
        for (int i = 0; i < 10; i++) {
            cout << i << " -> ";
            Emp* t = slots[i];
            if (!t) cout << "NULL";
            while (t) {
                cout << t->id << "(" << t->name << ")";
                t = t->next;
                if (t) cout << " -> ";
            }
            cout << endl;
        }
    }
};

int main() {
    cout << "===== TASK 3 : EMPLOYEES =====" << endl;
    EmployeeTable et;
    et.insertEmp(301, "Kamran", 60000);
    et.insertEmp(311, "Nida", 75000);
    et.insertEmp(321, "Farhan", 52000);
    et.insertEmp(302, "Maria", 90000);
    et.insertEmp(312, "Talha", 48000);
    et.insertEmp(322, "Sana", 66000);

    et.showAll();
    et.showTable();

    cout << "\nInsert 303:" << endl;
    et.insertEmp(303, "Imran", 58000);
    et.showTable();

    cout << "\nSearch 312 and 999:" << endl;
    et.searchEmp(312);
    et.searchEmp(999);

    cout << "\nUpdate 321:" << endl;
    et.updateEmp(321, "Farhan Ali", 61000);
    et.showTable();
    et.showAll();

    cout << "\nDelete 311 and 777:" << endl;
    et.deleteEmp(311);
    et.deleteEmp(777);
    et.showTable();

    return 0;
}
