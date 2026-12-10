#include <iostream>
using namespace std;

struct Node {
    char name[30];
    Node* next;
};

Node *front = NULL, *rear = NULL;
int total = 0;

void insertPassenger() {
    Node* n = new Node;
    cout << "Enter passenger name: ";
    cin >> n->name;
    n->next = NULL;
    if (rear == NULL) front = rear = n;
    else {
        rear->next = n;
        rear = n;
    }
    total++;
}

void displayFront() {
    if (front == NULL) cout << "Queue is empty!\n";
    else cout << "Front passenger: " << front->name << endl;
}

void removeFront() {
    if (front == NULL) {
        cout << "Queue is empty!\n";
        return;
    }
    Node* t = front;
    cout << "Removed: " << t->name << endl;
    front = front->next;
    if (front == NULL) rear = NULL;
    delete t;
    total--;
}

int main() {
    int ch;
    do {
        cout << "\n1.Insert at Rear  2.Display Front  3.Remove Front  4.Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) insertPassenger();
        else if (ch == 2) displayFront();
        else if (ch == 3) removeFront();
    } while (ch != 4);
    cout << "Passengers left in queue: " << total << endl;
    return 0;
}

// A3 Q5 (Unit III - Stack & Queue): Ticket agent passenger queue: insert at rear, display front, remove front, display remaining count before exit.
