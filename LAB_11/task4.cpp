#include <iostream>
#include <string>
using namespace std;

class Patient {
public:
    int pid;
    string name;
    int age;
    string doctor;
    Patient* next;
    Patient(int p, string n, int a, string d) {
        pid = p; name = n; age = a; doctor = d;
        next = nullptr;
    }
};

class PatientTable {
    Patient* data[10];
public:
    PatientTable() {
        for (int i = 0; i < 10; i++) data[i] = nullptr;
    }

    int getIndex(int pid) { return pid % 10; }

    void insertPatient(int pid, string name, int age, string doc) {
        int i = getIndex(pid);
        Patient* p = new Patient(pid, name, age, doc);
        p->next = data[i];
        data[i] = p;
    }

    Patient* searchPatient(int pid) {
        Patient* t = data[getIndex(pid)];
        while (t != nullptr) {
            if (t->pid == pid) return t;
            t = t->next;
        }
        return nullptr;
    }

    void deletePatient(int pid) {
        int i = getIndex(pid);
        Patient* cur = data[i];
        Patient* prev = nullptr;
        while (cur != nullptr && cur->pid != pid) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) {
            cout << "Patient " << pid << " not found" << endl;
            return;
        }
        if (prev) prev->next = cur->next;
        else data[i] = cur->next;
        delete cur;
        cout << "Patient " << pid << " deleted" << endl;
    }

    void updatePatient(int pid, string name, int age, string doc) {
        Patient* p = searchPatient(pid);
        if (p == nullptr) {
            cout << "Patient " << pid << " not found" << endl;
            return;
        }
        p->name = name;
        p->age = age;
        p->doctor = doc;
        cout << "Patient " << pid << " updated" << endl;
    }

    void displayAll() {
        cout << "All patients:" << endl;
        for (int i = 0; i < 10; i++) {
            Patient* t = data[i];
            while (t) {
                cout << t->pid << " | " << t->name << " | " << t->age << " | Dr. " << t->doctor << endl;
                t = t->next;
            }
        }
    }

    void displayTable() {
        cout << "Hash table:" << endl;
        for (int i = 0; i < 10; i++) {
            cout << "[" << i << "] ";
            Patient* t = data[i];
            if (t == nullptr) cout << "empty";
            while (t) {
                cout << t->pid << " ";
                if (t->next) cout << "-> ";
                t = t->next;
            }
            cout << endl;
        }
    }
};

int main() {
    cout << "===== TASK 4 : PATIENTS =====" << endl;
    PatientTable pt;
    pt.insertPatient(401, "Rabia", 34, "Ahmed");
    pt.insertPatient(411, "Danish", 45, "Fatima");
    pt.insertPatient(421, "Noor", 28, "Ahmed");
    pt.insertPatient(402, "Saad", 60, "Khalid");
    pt.insertPatient(412, "Iqra", 22, "Fatima");
    pt.insertPatient(422, "Waqas", 51, "Khalid");
    pt.insertPatient(403, "Laiba", 19, "Ahmed");

    pt.displayAll();
    pt.displayTable();

    cout << "\nInsert 413:" << endl;
    pt.insertPatient(413, "Adeel", 39, "Fatima");
    pt.displayTable();

    cout << "\nSearch 422 and 450:" << endl;
    Patient* p = pt.searchPatient(422);
    if (p) cout << "Found: " << p->pid << " " << p->name << " " << p->age << " Dr. " << p->doctor << endl;
    p = pt.searchPatient(450);
    if (!p) cout << "450 not found" << endl;

    cout << "\nUpdate 402:" << endl;
    pt.updatePatient(402, "Saad Ahmed", 61, "Ahmed");
    pt.displayAll();
    pt.displayTable();

    cout << "\nDelete 421 and 999:" << endl;
    pt.deletePatient(421);
    pt.deletePatient(999);
    pt.displayAll();
    pt.displayTable();

    return 0;
}
