#include <iostream>
#include <string>
using namespace std;

class StudentNode {
public:
    int id;
    string name;
    string dept;
    StudentNode* next;
    StudentNode(int i, string n, string d) {
        id = i; name = n; dept = d; next = NULL;
    }
};

class StudentTable {
    StudentNode* table[10];
public:
    StudentTable() {
        for (int i = 0; i < 10; i++) table[i] = NULL;
    }
    int hashFn(int id) { return id % 10; }

    void insertStudent(int id, string name, string dept) {
        int idx = hashFn(id);
        StudentNode* n = new StudentNode(id, name, dept);
        if (table[idx] == NULL) {
            table[idx] = n;
            return;
        }
        StudentNode* t = table[idx];
        while (t->next != NULL) t = t->next;
        t->next = n;
    }

    StudentNode* searchStudent(int id) {
        StudentNode* t = table[hashFn(id)];
        while (t != NULL) {
            if (t->id == id) return t;
            t = t->next;
        }
        return NULL;
    }

    bool deleteStudent(int id) {
        int idx = hashFn(id);
        StudentNode* t = table[idx];
        StudentNode* prev = NULL;
        while (t != NULL && t->id != id) {
            prev = t;
            t = t->next;
        }
        if (t == NULL) return false;
        if (prev == NULL) table[idx] = t->next;
        else prev->next = t->next;
        delete t;
        return true;
    }

    bool updateStudent(int id, string name, string dept) {
        StudentNode* s = searchStudent(id);
        if (!s) return false;
        s->name = name;
        s->dept = dept;
        return true;
    }

    int countAt(int idx) {
        int c = 0;
        StudentNode* t = table[idx];
        while (t) { c++; t = t->next; }
        return c;
    }

    void display() {
        for (int i = 0; i < 10; i++) {
            cout << "Index " << i << " : ";
            StudentNode* t = table[i];
            if (!t) cout << "empty";
            while (t) {
                cout << "[" << t->id << " " << t->name << " " << t->dept << "]";
                if (t->next) cout << " -> ";
                t = t->next;
            }
            cout << "   (students: " << countAt(i) << ")" << endl;
        }
    }
};

int main() {
    cout << "===== TASK 1 : STUDENTS =====" << endl;
    StudentTable st;
    st.insertStudent(105, "Ali", "CS");
    st.insertStudent(115, "Sara", "DS");
    st.insertStudent(125, "Hamza", "SE");
    st.insertStudent(135, "Ayesha", "AI");
    st.insertStudent(106, "Usman", "CS");
    st.insertStudent(116, "Hina", "DS");
    st.insertStudent(126, "Bilal", "SE");

    cout << "\nAfter insertion:" << endl;
    st.display();

    cout << "\nSearching 125 and 999:" << endl;
    StudentNode* f = st.searchStudent(125);
    if (f) cout << "Found: " << f->id << " " << f->name << " " << f->dept << endl;
    f = st.searchStudent(999);
    if (!f) cout << "999 not found" << endl;

    cout << "\nInserting 107 and updating 115:" << endl;
    st.insertStudent(107, "Zain", "AI");
    if (st.updateStudent(115, "Sara Khan", "AI")) cout << "115 updated" << endl;
    st.display();

    cout << "\nDeleting 135 and 106:" << endl;
    if (st.deleteStudent(135)) cout << "135 deleted" << endl;
    if (st.deleteStudent(106)) cout << "106 deleted" << endl;
    st.display();

    cout << "\nStudents per index:" << endl;
    for (int i = 0; i < 10; i++) cout << "Index " << i << " = " << st.countAt(i) << endl;

    return 0;
}
