#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    Node* next;
};

Node *front = NULL, *rear = NULL;
int cnt = 0;

void enqueue(string name) {
    Node* n = new Node{name, NULL};
    if (!rear) front = rear = n;
    else { rear->next = n; rear = n; }
    cnt++;
}

void showFront() {
    if (!front) cout << "Queue empty.\n";
    else cout << "Front passenger: " << front->name << "\n";
}

void dequeue() {
    if (!front) {
        cout << "Queue empty.\n";
        return;
    }
    Node* t = front;
    cout << "Removed: " << t->name << "\n";
    front = front->next;
    if (!front) rear = NULL;
    delete t;
    cnt--;
}

int main() {
    int ch;
    string name;
    do {
        cout << "\n1.Insert Rear 2.Display Front 3.Remove Front 0.Exit: ";
        cin >> ch;
        if (ch == 1) {
            cout << "Enter name: ";
            cin >> name;
            enqueue(name);
        } else if (ch == 2) {
            showFront();
        } else if (ch == 3) {
            dequeue();
        }
    } while (ch != 0);

    cout << "Passengers left in queue: " << cnt << "\n";
    return 0;
}
