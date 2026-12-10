#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct FacultySlot {
    int id;
    string name;
    string dept;
    int chain;
    bool occupied;
};

class FacultyHashChainingWithoutReplacement {
private:
    FacultySlot table[TABLE_SIZE];

    int hashFunc(int id) const {
        return (id % TABLE_SIZE + TABLE_SIZE) % TABLE_SIZE;
    }

public:
    FacultyHashChainingWithoutReplacement() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = {-1, "", "", -1, false};
        }
    }

    void insert(int id, const string& name, const string& dept) {
        int home = hashFunc(id);

        if (!table[home].occupied) {
            table[home] = {id, name, dept, -1, true};
            cout << "Inserted ID " << id << " at home index " << home << ".\n";
            return;
        }
        if (table[home].id == id) {
            cout << "Duplicate faculty ID!\n";
            return;
        }

        // Find an empty slot using linear probing
        int emptyIdx = (home + 1) % TABLE_SIZE;
        while (emptyIdx != home && table[emptyIdx].occupied) {
            if (table[emptyIdx].id == id) {
                cout << "Duplicate faculty ID!\n";
                return;
            }
            emptyIdx = (emptyIdx + 1) % TABLE_SIZE;
        }
        if (emptyIdx == home) {
            cout << "Hash table is full!\n";
            return;
        }

        table[emptyIdx] = {id, name, dept, -1, true};

        // Link to the end of the chain starting at a matching hash or home index
        int curr = home;
        while (curr != -1 && hashFunc(table[curr].id) != home) {
            curr = (curr + 1) % TABLE_SIZE;
            if (curr == home) {
                curr = -1;
                break;
            }
        }

        if (curr != -1) {
            while (table[curr].chain != -1) {
                curr = table[curr].chain;
            }
            table[curr].chain = emptyIdx;
        }

        cout << "Inserted ID " << id << " at index " << emptyIdx
             << " (without replacement, home=" << home << ").\n";
    }

    void search(int id) const {
        int home = hashFunc(id);
        int curr = home;

        // First find start of chain for this hash value if home slot holds a different hash
        if (!table[home].occupied) {
            cout << "Faculty ID " << id << " not found.\n";
            return;
        }

        if (hashFunc(table[home].id) != home) {
            int probe = (home + 1) % TABLE_SIZE;
            curr = -1;
            while (probe != home) {
                if (table[probe].occupied && hashFunc(table[probe].id) == home) {
                    curr = probe;
                    break;
                }
                probe = (probe + 1) % TABLE_SIZE;
            }
        }

        while (curr != -1) {
            if (table[curr].id == id) {
                cout << "Found at index " << curr << ": "
                     << table[curr].name << " (" << table[curr].dept << ")\n";
                return;
            }
            curr = table[curr].chain;
        }

        cout << "Faculty ID " << id << " not found.\n";
    }

    void display() const {
        cout << "\nIdx\tID\tName\tDept\tChain\n";
        cout << "--------------------------------------\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (table[i].occupied) {
                cout << i << "\t" << table[i].id << "\t" << table[i].name
                     << "\t" << table[i].dept << "\t" << table[i].chain << "\n";
            } else {
                cout << i << "\t--\t--\t--\t-1\n";
            }
        }
    }
};

int main() {
    FacultyHashChainingWithoutReplacement ht;
    int choice, id;
    string name, dept;

    do {
        cout << "\n--- Faculty Hash Table (Chaining Without Replacement) ---\n";
        cout << "1. Insert Faculty\n";
        cout << "2. Search Faculty by ID\n";
        cout << "3. Display Table\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Faculty ID, Name, Dept: ";
                cin >> id >> name >> dept;
                ht.insert(id, name, dept);
                break;
            case 2:
                cout << "Enter Faculty ID to search: ";
                cin >> id;
                ht.search(id);
                break;
            case 3:
                ht.display();
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
