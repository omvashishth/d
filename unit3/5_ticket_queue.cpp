#include <iostream>
#include <string>
using namespace std;

struct Passenger {
    string name;
    Passenger* next;
};

class TicketQueue {
private:
    Passenger* frontPtr;
    Passenger* rearPtr;
    int count;

public:
    TicketQueue() : frontPtr(nullptr), rearPtr(nullptr), count(0) {}

    ~TicketQueue() {
        while (frontPtr) {
            Passenger* t = frontPtr;
            frontPtr = frontPtr->next;
            delete t;
        }
    }

    void enqueue(const string& name) {
        Passenger* node = new Passenger{name, nullptr};
        if (!rearPtr) {
            frontPtr = rearPtr = node;
        } else {
            rearPtr->next = node;
            rearPtr = node;
        }
        count++;
        cout << name << " added to the rear of the queue.\n";
    }

    void displayFront() const {
        if (!frontPtr) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Passenger at front: " << frontPtr->name << "\n";
    }

    void dequeue() {
        if (!frontPtr) {
            cout << "Queue is empty. No passenger to remove.\n";
            return;
        }
        Passenger* temp = frontPtr;
        cout << "Removed passenger from front: " << temp->name << "\n";
        frontPtr = frontPtr->next;
        if (!frontPtr) rearPtr = nullptr;
        delete temp;
        count--;
    }

    int size() const {
        return count;
    }
};

int main() {
    TicketQueue q;
    int choice;
    string name;

    do {
        cout << "\n--- Ticket Agent Passenger Queue ---\n";
        cout << "1. Insert Passenger at Rear\n";
        cout << "2. Display Passenger at Front\n";
        cout << "3. Remove Passenger from Front\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Enter passenger name: ";
                getline(cin, name);
                q.enqueue(name);
                break;
            case 2:
                q.displayFront();
                break;
            case 3:
                q.dequeue();
                break;
            case 0:
                cout << "Number of passengers left in queue: " << q.size() << "\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
