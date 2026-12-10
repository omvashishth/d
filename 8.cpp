#include <iostream>
using namespace std;

struct Node {
    int roll;
    Node* next;
};

bool exists(Node* head, int r) {
    while (head != NULL) {
        if (head->roll == r) return true;
        head = head->next;
    }
    return false;
}

void insert(Node* &head, int r) {
    if (!exists(head, r)) {
        Node* n = new Node;
        n->roll = r;
        n->next = head;
        head = n;
    }
}

void display(Node* head) {
    while (head != NULL) {
        cout << head->roll << " ";
        head = head->next;
    }
    cout << "\n";
}

int main() {
    int total, nA, nB, r, uniCount = 0;
    Node *A = NULL, *B = NULL, *both = NULL, *either = NULL, *uni = NULL;

    cout << "Enter total students: ";
    cin >> total;

    cout << "Cricket count and rolls: ";
    cin >> nA;
    for (int i = 0; i < nA; i++) {
        cin >> r;
        insert(A, r);
        insert(uni, r);
    }

    cout << "Football count and rolls: ";
    cin >> nB;
    for (int i = 0; i < nB; i++) {
        cin >> r;
        insert(B, r);
        insert(uni, r);
    }

    for (Node* p = A; p != NULL; p = p->next) {
        if (exists(B, p->roll)) insert(both, p->roll);
        else insert(either, p->roll);
    }
    for (Node* p = B; p != NULL; p = p->next) {
        if (!exists(A, p->roll)) insert(either, p->roll);
    }
    for (Node* p = uni; p != NULL; p = p->next) {
        uniCount++;
    }

    cout << "Both: ";
    display(both);
    cout << "Either not both: ";
    display(either);
    cout << "Neither: " << (total - uniCount) << "\n";
    return 0;
}
