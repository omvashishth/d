#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct Faculty {
    int id;
    string name;
    string dept;
    bool occupied;
};

class FacultyHashLinear {
private:
    Faculty table[TABLE_SIZE];

    int hashFunc(int id) const {
        return (id % TABLE_SIZE + TABLE_SIZE) % TABLE_SIZE;
    }

public:
    FacultyHashLinear() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i].id = -1;
            table[i].occupied = false;
        }
    }

    void insert(int id, const string& name, const string& dept) {
        int idx = hashFunc(id);
        int start = idx;
        do {
            if (!table[idx].occupied) {
                table[idx] = {id, name, dept, true};
                cout << "Inserted ID " << id << " at index " << idx << ".\n";
                return;
            }
            if (table[idx].id == id) {
                cout << "Duplicate faculty ID!\n";
                return;
            }
            idx = (idx + 1) % TABLE_SIZE;
        } while (idx != start);

        cout << "Hash table is full!\n";
    }

    void search(int id) const {
        int idx = hashFunc(id);
        int start = idx;
        int probes = 0;
        do {
            probes++;
            if (!table[idx].occupied) break;
            if (table[idx].id == id) {
                cout << "Found at index " << idx << " (probes: " << probes << "): "
                     << table[idx].name << " (" << table[idx].dept << ")\n";
                return;
            }
            idx = (idx + 1) % TABLE_SIZE;
        } while (idx != start);

        cout << "Faculty ID " << id << " not found.\n";
    }

    void display() const {
        cout << "\nIndex\tID\tName\tDept\n";
        cout << "--------------------------------\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (table[i].occupied) {
                cout << i << "\t" << table[i].id << "\t"
                     << table[i].name << "\t" << table[i].dept << "\n";
            } else {
                cout << i << "\t--\t--\t--\n";
            }
        }
    }
};

int main() {
    FacultyHashLinear ht;
    int choice, id;
    string name, dept;

    do {
        cout << "\n--- Faculty Hash Table (Linear Probing) ---\n";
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
