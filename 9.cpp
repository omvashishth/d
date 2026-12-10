#include <iostream>
using namespace std;

struct Term {
    int coeff;
    int exp;
    Term* next;
};

void insertTerm(Term* &h, int c, int e) {
    if (c == 0) return;
    Term* n = new Term;
    n->coeff = c;
    n->exp = e;
    n->next = NULL;

    if (h == NULL || e > h->exp) {
        n->next = h;
        h = n;
        return;
    }
    Term *cur = h, *prev = NULL;
    while (cur != NULL && cur->exp > e) {
        prev = cur;
        cur = cur->next;
    }
    if (cur != NULL && cur->exp == e) {
        cur->coeff += c;
        delete n;
    } else {
        n->next = cur;
        prev->next = n;
    }
}

void readPoly(Term* &h) {
    int n, c, e;
    cout << "Number of terms: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Coeff & Exp: ";
        cin >> c >> e;
        insertTerm(h, c, e);
    }
}

void display(Term* h) {
    int first = 1;
    while (h != NULL) {
        if (h->coeff != 0) {
            if (!first) cout << " + ";
            cout << h->coeff << "x^" << h->exp;
            first = 0;
        }
        h = h->next;
    }
    if (first) cout << "0";
    cout << endl;
}

Term* addPoly(Term* p1, Term* p2) {
    Term* res = NULL;
    while (p1 != NULL && p2 != NULL) {
        if (p1->exp > p2->exp) {
            insertTerm(res, p1->coeff, p1->exp);
            p1 = p1->next;
        } else if (p2->exp > p1->exp) {
            insertTerm(res, p2->coeff, p2->exp);
            p2 = p2->next;
        } else {
            insertTerm(res, p1->coeff + p2->coeff, p1->exp);
            p1 = p1->next;
            p2 = p2->next;
        }
    }
    while (p1 != NULL) { insertTerm(res, p1->coeff, p1->exp); p1 = p1->next; }
    while (p2 != NULL) { insertTerm(res, p2->coeff, p2->exp); p2 = p2->next; }
    return res;
}

int main() {
    Term *p1 = NULL, *p2 = NULL;
    cout << "Polynomial 1:\n";
    readPoly(p1);
    cout << "Polynomial 2:\n";
    readPoly(p2);

    cout << "\nP1 = "; display(p1);
    cout << "P2 = "; display(p2);
    cout << "Sum = "; display(addPoly(p1, p2));
    return 0;
}

// A2 Q4 (Unit II - Linked List): Addition of two polynomials using singly linked list.
