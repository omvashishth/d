#include <iostream>
using namespace std;

struct Faculty {
    int id;
    char name[30];
};

Faculty table[50];
int n;

void insert() {
    int id;
    cout << "Enter Faculty ID: ";
    cin >> id;
    int home = (id % n + n) % n;
    for (int i = 0; i < n; i++) {
        int pos = (home + i) % n;
        if (table[pos].id == -1) {
            table[pos].id = id;
            cout << "Enter Name: ";
            cin >> table[pos].name;
            cout << "Inserted at index " << pos << endl;
            return;
        }
    }
    cout << "Table full!\n";
}

void search() {
    int id;
    cout << "Enter ID to search: ";
    cin >> id;
    int home = (id % n + n) % n;
    for (int i = 0; i < n; i++) {
        int pos = (home + i) % n;
        if (table[pos].id == -1) break;
        if (table[pos].id == id) {
            cout << "Found at index " << pos << ": " << table[pos].name << endl;
            return;
        }
    }
    cout << "Not found!\n";
}

void display() {
    cout << "\nIndex\tID\tName\n";
    for (int i = 0; i < n; i++) {
        if (table[i].id != -1) cout << i << "\t" << table[i].id << "\t" << table[i].name << endl;
        else cout << i << "\t-\t-\n";
    }
}

int main() {
    cout << "Enter table size (max 50): ";
    cin >> n;
    for (int i = 0; i < n; i++) table[i].id = -1;

    int ch;
    do {
        cout << "\n1.Insert  2.Search  3.Display  4.Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) insert();
        else if (ch == 2) search();
        else if (ch == 3) display();
    } while (ch != 4);
    return 0;
}

// A2 Q5 (Unit II - Hashing): Simulate faculty database as a hash table; search by ID using MOD hash function and linear probing.
