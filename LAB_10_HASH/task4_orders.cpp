#include <iostream>
#include <string>
using namespace std;

class Order {
public:
    int orderId;
    string customer;
    string product;
    int occupied;
    Order() {
        orderId = 0;
        occupied = 0;
    }
};

class OrderHash {
    Order data[10];
    const int SIZE = 10;
public:
    int getIndex(int id) {
        return id % SIZE;
    }
    void insertOrder(int id, string c, string p) {
        int index = getIndex(id);
        int checked = 0;
        while (data[index].occupied == 1) {
            cout << "Collision: order " << id << " wanted index " << index << endl;
            index = (index + 1) % SIZE;
            checked++;
            if (checked == SIZE) {
                cout << "Hash table full!" << endl;
                return;
            }
        }
        data[index].orderId = id;
        data[index].customer = c;
        data[index].product = p;
        data[index].occupied = 1;
        cout << "Order " << id << " inserted at index " << index << endl;
    }
    void displayTable() {
        cout << endl << "Index  OrderID  Customer  Product" << endl;
        for (int i = 0; i < SIZE; i++) {
            cout << i << "      ";
            if (data[i].occupied)
                cout << data[i].orderId << "      " << data[i].customer << "     " << data[i].product << endl;
            else
                cout << "empty" << endl;
        }
    }
};

int main() {
    OrderHash oh;
    oh.insertOrder(501, "Ali", "Laptop");
    oh.insertOrder(511, "Ahmed", "Mobile");
    oh.insertOrder(521, "Sara", "Headphones");
    oh.insertOrder(506, "Bilal", "Keyboard");
    oh.insertOrder(516, "Ayesha", "Mouse");
    oh.insertOrder(526, "Hassan", "Monitor");
    oh.insertOrder(508, "Fatima", "Printer");
    oh.insertOrder(518, "Usman", "Tablet");
    oh.displayTable();
    return 0;
}
