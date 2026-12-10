#include <iostream>
#include <string>
using namespace std;

struct Order {
    int orderId;
    string item;
};

class PizzaQueue {
private:
    Order* arr;
    int capacity;
    int frontIdx;
    int rearIdx;
    int count;
    int nextId;

public:
    PizzaQueue(int n) : capacity(n), frontIdx(0), rearIdx(-1), count(0), nextId(1) {
        arr = new Order[capacity];
    }

    ~PizzaQueue() {
        delete[] arr;
    }

    bool isFull() const { return count == capacity; }
    bool isEmpty() const { return count == 0; }

    void placeOrder(const string& item) {
        if (isFull()) {
            cout << "Sorry! Maximum " << capacity << " pending orders reached.\n";
            return;
        }
        rearIdx = (rearIdx + 1) % capacity;
        arr[rearIdx] = {nextId++, item};
        count++;
        cout << "Order #" << arr[rearIdx].orderId << " (" << item << ") placed! (Cannot be cancelled)\n";
    }

    void serveOrder() {
        if (isEmpty()) {
            cout << "No pending orders to serve.\n";
            return;
        }
        Order served = arr[frontIdx];
        frontIdx = (frontIdx + 1) % capacity;
        count--;
        cout << "Served Order #" << served.orderId << " (" << served.item << ") on FCFS basis.\n";
    }

    void displayOrders() const {
        if (isEmpty()) {
            cout << "No pending orders.\n";
            return;
        }
        cout << "\n--- Pending Pizza Orders (FCFS) ---\n";
        for (int i = 0; i < count; i++) {
            int idx = (frontIdx + i) % capacity;
            cout << "Order #" << arr[idx].orderId << " : " << arr[idx].item << "\n";
        }
    }
};

int main() {
    int n;
    cout << "Enter maximum number of orders (n): ";
    cin >> n;
    if (n <= 0) {
        cout << "Invalid capacity.\n";
        return 0;
    }

    PizzaQueue pq(n);
    int choice;
    string item;

    do {
        cout << "\n--- Pizza Parlour (Circular Queue) ---\n";
        cout << "1. Place Order\n";
        cout << "2. Serve Order (FCFS)\n";
        cout << "3. Display Pending Orders\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Enter pizza name: ";
                getline(cin, item);
                pq.placeOrder(item);
                break;
            case 2:
                pq.serveOrder();
                break;
            case 3:
                pq.displayOrders();
                break;
            case 0:
                cout << "Closing parlour...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
