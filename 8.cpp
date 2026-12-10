#include <iostream>
using namespace std;

struct Node {
    int roll;
    Node* next;
};

int exists(Node* h, int r) {
    while (h != NULL) {
        if (h->roll == r) return 1;
        h = h->next;
    }
    return 0;
}

void insert(Node* &h, int r) {
    if (exists(h, r)) return;
    Node* n = new Node;
    n->roll = r;
    n->next = NULL;
    if (h == NULL) {
        h = n;
        return;
    }
    Node* t = h;
    while (t->next != NULL) t = t->next;
    t->next = n;
}

void display(Node* h) {
    if (h == NULL) {
        cout << "None\n";
        return;
    }
    while (h != NULL) {
        cout << h->roll << " ";
        h = h->next;
    }
    cout << endl;
}

int main() {
    int total, nA, nB, r;
    Node *A = NULL, *B = NULL, *both = NULL, *sym = NULL;

    cout << "Total students: ";
    cin >> total;
    cout << "Count of Cricket students (Set A): ";
    cin >> nA;
    cout << "Enter roll numbers: ";
    for (int i = 0; i < nA; i++) {
        cin >> r;
        insert(A, r);
    }

    cout << "Count of Football students (Set B): ";
    cin >> nB;
    cout << "Enter roll numbers: ";
    for (int i = 0; i < nB; i++) {
        cin >> r;
        insert(B, r);
    }

    int countA = 0, countB = 0, countBoth = 0;
    for (Node* t = A; t != NULL; t = t->next) {
        countA++;
        if (exists(B, t->roll)) {
            insert(both, t->roll);
            countBoth++;
        } else {
            insert(sym, t->roll);
        }
    }
    for (Node* t = B; t != NULL; t = t->next) {
        countB++;
        if (!exists(A, t->roll)) insert(sym, t->roll);
    }

    cout << "\nBoth Cricket & Football: ";
    display(both);
    cout << "Either Cricket or Football (not both): ";
    display(sym);
    int neither = total - (countA + countB - countBoth);
    cout << "Neither Cricket nor Football (count): " << (neither < 0 ? 0 : neither) << endl;

    return 0;
}

// A2 Q3 (Unit II - Linked List): Two student sports sets (Cricket, Football) using linked lists: both, either but not both, count liking neither.
