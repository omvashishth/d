#include <iostream>
#include <string>
using namespace std;

struct Faculty {
    int id;
    string name;
    int chain;
};

Faculty ht[10];

void init() {
    for (int i = 0; i < 10; i++) {
        ht[i].id = -1;
        ht[i].chain = -1;
    }
}

void insert(int id, string name) {
    int home = id % 10;
    if (ht[home].id == -1) {
        ht[home] = {id, name, -1};
        cout << "Inserted at " << home << "\n";
        return;
    }

    int pos = (home + 1) % 10;
    while (pos != home && ht[pos].id != -1) pos = (pos + 1) % 10;
    if (pos == home) {
        cout << "Hash table full.\n";
        return;
    }

    int curr = home;
    bool foundChain = false;
    do {
        if (ht[curr].id != -1 && ht[curr].id % 10 == home) {
            foundChain = true;
            break;
        }
        curr = (curr + 1) % 10;
    } while (curr != home);

    if (foundChain) {
        while (ht[curr].chain != -1) curr = ht[curr].chain;
        ht[curr].chain = pos;
    }
    ht[pos] = {id, name, -1};
    cout << "Inserted at " << pos << "\n";
}

void search(int id) {
    int home = id % 10;
    if (ht[home].id == -1) {
        cout << "Not found.\n";
        return;
    }
    int curr = home;
    if (ht[curr].id % 10 != home) {
        curr = (home + 1) % 10;
        while (curr != home && (ht[curr].id == -1 || ht[curr].id % 10 != home)) {
            curr = (curr + 1) % 10;
        }
        if (curr == home) {
            cout << "Not found.\n";
            return;
        }
    }
    while (curr != -1) {
        if (ht[curr].id == id) {
            cout << "Found at " << curr << ": " << ht[curr].name << "\n";
            return;
        }
        curr = ht[curr].chain;
    }
    cout << "Not found.\n";
}

void display() {
    for (int i = 0; i < 10; i++) {
        cout << i << ": " << ht[i].id << " " << ht[i].name << " chain=" << ht[i].chain << "\n";
    }
}

int main() {
    init();
    int ch, id;
    string name;
    do {
        cout << "\n1.Insert 2.Search 3.Display 0.Exit: ";
        cin >> ch;
        if (ch == 1) { cin >> id >> name; insert(id, name); }
        else if (ch == 2) { cin >> id; search(id); }
        else if (ch == 3) display();
    } while (ch != 0);
    return 0;
}
