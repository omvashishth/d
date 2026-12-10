#include <iostream>
using namespace std;

struct Node {
    char name[50];
    Node* next;
};

Node *front = NULL, *rear = NULL;
int cnt = 0;

void copyStr(char d[], const char s[]) {
    int i = 0;
    while (s[i] != '\0') { d[i] = s[i]; i++; }
    d[i] = '\0';
}

void enqueue(const char name[]) {
    Node* n = new Node;
    copyStr(n->name, name);
    n->next = NULL;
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
    char name[50];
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
