#include <iostream>
using namespace std;

struct Node {
    int price;
    Node* next;
};

struct StockStack {
    Node* top;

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
};

int main() {
    StockStack s;
    s.top = NULL;

    int ch, price;
    do {
        cout << "\n1.record  2.remove  3.latest  4.isEmpty  5.Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) {
            cout << "Enter price: ";
            cin >> price;
            s.record(price);
        } else if (ch == 2) {
            int x = s.remove();
            if (x == -1) cout << "Empty!\n";
            else cout << "Removed: " << x << endl;
        } else if (ch == 3) {
            int x = s.latest();
            if (x == -1) cout << "Empty!\n";
            else cout << "Latest: " << x << endl;
        } else if (ch == 4) {
            cout << (s.isEmpty() ? "Empty\n" : "Not Empty\n");
        }
    } while (ch != 5);
    return 0;
}

// A3 Q1 (Unit III - Stack & Queue): Stock price tracker using stack implemented with linked list: record(price), remove(), latest(), isEmpty().
