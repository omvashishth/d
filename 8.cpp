#include <iostream>
using namespace std;

struct Node {
    int roll;
    Node* next;
};

class StudentSet {
public:
    Node* head;
    StudentSet() : head(nullptr) {}

    ~StudentSet() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    bool contains(int roll) const {
        Node* curr = head;
        while (curr) {
            if (curr->roll == roll) return true;
            curr = curr->next;
        }
        return false;
    }

    void insert(int roll) {
        if (contains(roll)) return;
        Node* node = new Node{roll, head};
        head = node;
    }

    int count() const {
        int c = 0;
        Node* curr = head;
        while (curr) {
            c++;
            curr = curr->next;
        }
        return c;
    }

    void display() const {
        if (!head) {
            cout << "{ }";
            return;
        }
        cout << "{ ";
        Node* curr = head;
        while (curr) {
            cout << curr->roll << " ";
            curr = curr->next;
        }
        cout << "}";
    }
};

int main() {
    int totalStudents, nA, nB, r;
    StudentSet setA, setB, both, eitherNotBoth, unionAB;

    cout << "Enter total number of students in SY Computer class: ";
    cin >> totalStudents;

    cout << "Enter number of students who like Cricket (Set A): ";
    cin >> nA;
    cout << "Enter roll numbers for Set A:\n";
    for (int i = 0; i < nA; i++) {
        cin >> r;
        setA.insert(r);
        unionAB.insert(r);
    }

    cout << "Enter number of students who like Football (Set B): ";
    cin >> nB;
    cout << "Enter roll numbers for Set B:\n";
    for (int i = 0; i < nB; i++) {
        cin >> r;
        setB.insert(r);
        unionAB.insert(r);
    }

    // a) Both Cricket and Football (A intersect B)
    for (Node* p = setA.head; p != nullptr; p = p->next) {
        if (setB.contains(p->roll)) {
            both.insert(p->roll);
        } else {
            eitherNotBoth.insert(p->roll);
        }
    }

    // b) Symmetric difference: (A - B) U (B - A)
    for (Node* q = setB.head; q != nullptr; q = q->next) {
        if (!setA.contains(q->roll)) {
            eitherNotBoth.insert(q->roll);
        }
    }

    int neitherCount = totalStudents - unionAB.count();
    if (neitherCount < 0) neitherCount = 0;

    cout << "\nSet A (Cricket): ";
    setA.display();
    cout << "\nSet B (Football): ";
    setB.display();

    cout << "\na) Students liking BOTH Cricket and Football: ";
    both.display();

    cout << "\nb) Students liking EITHER Cricket or Football, but NOT both: ";
    eitherNotBoth.display();

    cout << "\nc) Number of students liking NEITHER Cricket nor Football: " << neitherCount << "\n";

    return 0;
}
