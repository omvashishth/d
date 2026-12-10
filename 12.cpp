#include <iostream>
using namespace std;

struct Node {
    int price;
    Node* next;
};

Node* top = NULL;

bool isEmpty() {
    return top == NULL;
}

void record(int price) {
    Node* n = new Node;
    n->price = price;
    n->next = top;
    top = n;
}

int remove() {
    if (isEmpty()) return -1;
    Node* t = top;
    int val = t->price;
    top = top->next;
    delete t;
    return val;
}

int latest() {
    if (isEmpty()) return -1;
    return top->price;
}

int main() {
    int ch, p;
    do {
        cout << "\n1.record 2.remove 3.latest 4.isEmpty 0.Exit: ";
        cin >> ch;
        if (ch == 1) {
            cout << "Enter price: ";
            cin >> p;
            record(p);
        } else if (ch == 2) {
            cout << "Removed: " << remove() << "\n";
        } else if (ch == 3) {
            cout << "Latest: " << latest() << "\n";
        } else if (ch == 4) {
            if (isEmpty()) cout << "Empty\n";
            else cout << "Not Empty\n";
        }
    } while (ch != 0);
    return 0;
}
