#include <iostream>
using namespace std;

struct Node {
    int c, e;
    Node* next;
};

void insertTerm(Node* &head, int c, int e) {
    if (c == 0) return;
    Node* prev = NULL;
    Node* curr = head;
    while (curr != NULL && curr->e > e) {
        prev = curr;
        curr = curr->next;
    }
    if (curr != NULL && curr->e == e) {
        curr->c += c;
        if (curr->c == 0) {
            if (prev == NULL) head = curr->next;
            else prev->next = curr->next;
            delete curr;
        }
    } else {
        Node* n = new Node;
        n->c = c;
        n->e = e;
        n->next = curr;
        if (prev == NULL) head = n;
        else prev->next = n;
    }
}

void readPoly(Node* &head) {
    int n, c, e;
    cout << "Enter number of terms: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Enter coeff and exp: ";
        cin >> c >> e;
        insertTerm(head, c, e);
    }
}

void display(const Node* head) {
    if (head == NULL) {
        cout << "0\n";
        return;
    }
    while (head != NULL) {
        cout << head->c << "x^" << head->e;
        if (head->next != NULL) cout << " + ";
        head = head->next;
    }
    cout << "\n";
}

Node* addPoly(const Node* a, const Node* b) {
    Node* res = NULL;
    while (a != NULL && b != NULL) {
        if (a->e > b->e) {
            insertTerm(res, a->c, a->e);
            a = a->next;
        } else if (b->e > a->e) {
            insertTerm(res, b->c, b->e);
            b = b->next;
        } else {
            insertTerm(res, a->c + b->c, a->e);
            a = a->next;
            b = b->next;
        }
    }
    while (a != NULL) {
        insertTerm(res, a->c, a->e);
        a = a->next;
    }
    while (b != NULL) {
        insertTerm(res, b->c, b->e);
        b = b->next;
    }
    return res;
}

int main() {
    Node *p1 = NULL, *p2 = NULL;
    cout << "Polynomial 1:\n";
    readPoly(p1);
    cout << "Polynomial 2:\n";
    readPoly(p2);

    Node* sum = addPoly(p1, p2);
    cout << "P1: "; display(p1);
    cout << "P2: "; display(p2);
    cout << "Sum: "; display(sum);
    return 0;
}
