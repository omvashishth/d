#include <iostream>
using namespace std;

struct Term {
    int coeff;
    int exp;
    Term* next;
};

class Polynomial {
private:
    Term* head;

public:
    Polynomial() : head(nullptr) {}

    ~Polynomial() {
        while (head) {
            Term* t = head;
            head = head->next;
            delete t;
        }
    }

    void insertTerm(int coeff, int exp) {
        if (coeff == 0) return;

        Term* prev = nullptr;
        Term* curr = head;
        while (curr && curr->exp > exp) {
            prev = curr;
            curr = curr->next;
        }

        if (curr && curr->exp == exp) {
            curr->coeff += coeff;
            if (curr->coeff == 0) {
                if (!prev) head = curr->next;
                else prev->next = curr->next;
                delete curr;
            }
        } else {
            Term* node = new Term{coeff, exp, curr};
            if (!prev) head = node;
            else prev->next = node;
        }
    }

    void read() {
        int n, c, e;
        cout << "Enter number of terms: ";
        cin >> n;
        for (int i = 0; i < n; i++) {
            cout << "Term " << (i + 1) << " (coeff exp): ";
            cin >> c >> e;
            insertTerm(c, e);
        }
    }

    void display() const {
        if (!head) {
            cout << "0\n";
            return;
        }
        Term* curr = head;
        bool first = true;
        while (curr) {
            if (!first && curr->coeff > 0) cout << " + ";
            else if (curr->coeff < 0) cout << (first ? "-" : " - ");

            int absC = (curr->coeff < 0) ? -curr->coeff : curr->coeff;
            if (curr->exp == 0 || absC != 1) cout << absC;
            if (curr->exp > 0) {
                cout << "x";
                if (curr->exp > 1) cout << "^" << curr->exp;
            }
            first = false;
            curr = curr->next;
        }
        cout << "\n";
    }

    static void add(const Polynomial& p1, const Polynomial& p2, Polynomial& res) {
        Term* a = p1.head;
        Term* b = p2.head;
        while (a && b) {
            if (a->exp > b->exp) {
                res.insertTerm(a->coeff, a->exp);
                a = a->next;
            } else if (b->exp > a->exp) {
                res.insertTerm(b->coeff, b->exp);
                b = b->next;
            } else {
                res.insertTerm(a->coeff + b->coeff, a->exp);
                a = a->next;
                b = b->next;
            }
        }
        while (a) {
            res.insertTerm(a->coeff, a->exp);
            a = a->next;
        }
        while (b) {
            res.insertTerm(b->coeff, b->exp);
            b = b->next;
        }
    }
};

int main() {
    Polynomial p1, p2, sum;
    cout << "--- Enter First Polynomial ---\n";
    p1.read();
    cout << "--- Enter Second Polynomial ---\n";
    p2.read();

    Polynomial::add(p1, p2, sum);

    cout << "\nP1(x) = "; p1.display();
    cout << "P2(x) = "; p2.display();
    cout << "Sum   = "; sum.display();

    return 0;
}
