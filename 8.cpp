#include <iostream>
using namespace std;

struct Node {
    int roll;
    Node* next;
};

bool exists(Node* head, int r) {
    while (head) {
        if (head->roll == r) return true;
        head = head->next;
    }
    return false;
}

void insert(Node* &head, int r) {
    if (exists(head, r)) return;
    head = new Node{r, head};
}

void display(Node* head) {
    while (head) {
        cout << head->roll << " ";
        head = head->next;
    }
    cout << "\n";
}

int main() {
    int total, nA, nB, r;
    Node *A = NULL, *B = NULL, *both = NULL, *either = NULL, *uni = NULL;

    cout << "Enter total students: ";
    cin >> total;

    cout << "Enter count and rolls for Cricket (Set A): ";
    cin >> nA;
    for (int i = 0; i < nA; i++) {
        cin >> r;
        insert(A, r);
        insert(uni, r);
    }

    cout << "Enter count and rolls for Football (Set B): ";
    cin >> nB;
    for (int i = 0; i < nB; i++) {
        cin >> r;
        insert(B, r);
        insert(uni, r);
    }

    for (Node* p = A; p; p = p->next) {
        if (exists(B, p->roll)) insert(both, p->roll);
        else insert(either, p->roll);
    }
    for (Node* p = B; p; p = p->next) {
        if (!exists(A, p->roll)) insert(either, p->roll);
    }

    int uniCount = 0;
    for (Node* p = uni; p; p = p->next) uniCount++;

    cout << "Both Cricket & Football: "; display(both);
    cout << "Either but not both: "; display(either);
    cout << "Neither count: " << (total - uniCount) << "\n";
    return 0;
}
