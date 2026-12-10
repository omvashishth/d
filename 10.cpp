#include <iostream>
using namespace std;

struct Faculty {
    int id;
    char name[50];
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
    }
}

void insert(int id, const char name[]) {
    int idx = id % 10;
    for (int i = 0; i < 10; i++) {
        int pos = (idx + i) % 10;
        if (ht[pos].id == -1) {
            ht[pos].id = id;
            copyStr(ht[pos].name, name);
            cout << "Inserted at index " << pos << "\n";
            return;
        }
    }
    cout << "Hash table full.\n";
}

void search(int id) {
    int idx = id % 10;
    for (int i = 0; i < 10; i++) {
        int pos = (idx + i) % 10;
        if (ht[pos].id == -1) break;
        if (ht[pos].id == id) {
            cout << "Found at " << pos << ": " << ht[pos].name << "\n";
            return;
        }
    }
    cout << "Not found.\n";
}

void display() {
    for (int i = 0; i < 10; i++) {
        cout << i << ": " << ht[i].id << " " << ht[i].name << "\n";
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
