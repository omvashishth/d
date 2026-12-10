#include <iostream>
using namespace std;

struct Faculty {
    int id;
    char name[50];
    int chain;
};

Faculty ht[10];

void copyStr(char d[], const char s[]) {
    int i = 0;
    while (s[i] != '\0') { d[i] = s[i]; i++; }
    d[i] = '\0';
}

void init() {
    for (int i = 0; i < 10; i++) {
        ht[i].id = -1;
        ht[i].name[0] = '\0';
        ht[i].chain = -1;
    }
}

void insert(int id, const char name[]) {
    int home = id % 10;
    if (ht[home].id == -1) {
        ht[home].id = id;
        copyStr(ht[home].name, name);
        ht[home].chain = -1;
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

    ht[pos].id = id;
    copyStr(ht[pos].name, name);
    ht[pos].chain = -1;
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
    char name[50];
    do {
        cout << "\n1.Insert 2.Search 3.Display 0.Exit: ";
        cin >> ch;
        if (ch == 1) { cin >> id >> name; insert(id, name); }
        else if (ch == 2) { cin >> id; search(id); }
        else if (ch == 3) display();
    } while (ch != 0);
    return 0;
}
