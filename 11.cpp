#include <iostream>
using namespace std;

struct Faculty {
    int id;
    char name[30];
    int chain;
};

Faculty table[50];
int n;

int hashKey(int id) {
    return (id % n + n) % n;
}

void insert() {
    int id;
    cout << "Enter Faculty ID: ";
    cin >> id;
    int home = hashKey(id);

    if (table[home].id == -1) {
        table[home].id = id;
        cout << "Enter Name: ";
        cin >> table[home].name;
        cout << "Inserted at index " << home << endl;
        return;
    }

    int pos = -1;
    for (int i = 1; i < n; i++) {
        int idx = (home + i) % n;
        if (table[idx].id == -1) {
            pos = idx;
            break;
        }
    }
    if (pos == -1) {
        cout << "Table full!\n";
        return;
    }

    table[pos].id = id;
    cout << "Enter Name: ";
    cin >> table[pos].name;

    int cur = -1;
    if (hashKey(table[home].id) == home) {
        cur = home;
    } else {
        for (int i = 1; i < n; i++) {
            int idx = (home + i) % n;
            if (idx == pos) break;
            if (table[idx].id != -1 && hashKey(table[idx].id) == home) {
                cur = idx;
                break;
            }
        }
    }
    if (cur != -1) {
        while (table[cur].chain != -1) cur = table[cur].chain;
        table[cur].chain = pos;
    }
    cout << "Inserted at index " << pos << endl;
}

void search() {
    int id;
    cout << "Enter ID to search: ";
    cin >> id;
    int home = hashKey(id);
    if (table[home].id == -1) {
        cout << "Not found!\n";
        return;
    }

    int cur = -1;
    if (hashKey(table[home].id) == home) {
        cur = home;
    } else {
        for (int i = 1; i < n; i++) {
            int idx = (home + i) % n;
            if (table[idx].id == -1) break;
            if (hashKey(table[idx].id) == home) {
                cur = idx;
                break;
            }
        }
    }

    while (cur != -1) {
        if (table[cur].id == id) {
            cout << "Found at index " << cur << ": " << table[cur].name << endl;
            return;
        }
        cur = table[cur].chain;
    }
    cout << "Not found!\n";
}

void display() {
    cout << "\nIndex\tID\tName\tChain\n";
    for (int i = 0; i < n; i++) {
        if (table[i].id != -1)
            cout << i << "\t" << table[i].id << "\t" << table[i].name << "\t" << table[i].chain << endl;
        else
            cout << i << "\t-\t-\t-1\n";
    }
}

int main() {
    cout << "Enter table size (max 50): ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        table[i].id = -1;
        table[i].chain = -1;
    }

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

// A2 Q6 (Unit II - Hashing): Simulate faculty database as a hash table; search by ID using divide hash function and linear probing with chaining without replacement.
