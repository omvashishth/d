#include <iostream>
using namespace std;

struct Order {
    int orderId;
    char pizzaName[50];
};

struct CircularQueue {
    Order items[100];
    int front;
    int rear;
    int maxSize;
    int nextId;
};

void initQueue(CircularQueue &q, int n) {
    q.front = -1;
    q.rear = -1;
    q.maxSize = n;
    q.nextId = 1;
}

int isEmpty(CircularQueue &q) {
    return q.front == -1;
}

int isFull(CircularQueue &q) {
    return (q.rear + 1) % q.maxSize == q.front;
}

void placeOrder(CircularQueue &q) {
    if (isFull(q)) {
        cout << "Order queue is full! Cannot accept more orders right now.\n";
        return;
    }
    Order o;
    o.orderId = q.nextId++;
    cout << "Enter Pizza Name: ";
    cin >> o.pizzaName;

    if (isEmpty(q)) {
        q.front = 0;
        q.rear = 0;
    } else {
        q.rear = (q.rear + 1) % q.maxSize;
    }
    q.items[q.rear] = o;
    cout << "Order #" << o.orderId << " (" << o.pizzaName << ") placed successfully.\n";
}

void serveOrder(CircularQueue &q) {
    if (isEmpty(q)) {
        cout << "No pending orders to serve!\n";
        return;
    }
    Order served = q.items[q.front];
    if (q.front == q.rear) {
        q.front = -1;
        q.rear = -1;
    } else {
        q.front = (q.front + 1) % q.maxSize;
    }
    cout << "Serving Order #" << served.orderId << " (" << served.pizzaName << ") on FCFS basis.\n";
}

void displayOrders(CircularQueue &q) {
    if (isEmpty(q)) {
        cout << "No pending orders.\n";
        return;
    }
    cout << "\nPending Orders (FCFS):\n";
    int i = q.front;
    while (true) {
        cout << "Order #" << q.items[i].orderId << " - " << q.items[i].pizzaName << endl;
        if (i == q.rear) {
            break;
        }
        i = (i + 1) % q.maxSize;
    }
}

int main() {
    int n;
    cout << "Enter maximum number of orders (n <= 100): ";
    cin >> n;
    if (n <= 0 || n > 100) {
        cout << "Invalid capacity!\n";
        return 0;
    }

    CircularQueue q;
    initQueue(q, n);

    int choice;
    do {
        cout << "\n--- Pizza Parlour Order System ---\n";
        cout << "1. Place Order\n";
        cout << "2. Serve Order (FCFS)\n";
        cout << "3. Display Pending Orders\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
            case 1:
                placeOrder(q);
                break;
            case 2:
                serveOrder(q);
                break;
            case 3:
                displayOrders(q);
                break;
            case 4:
                cout << "Closing Pizza Parlour system...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}

// A3 Q4 (Unit III - Stack & Queue): Pizza parlour accepting max n orders on FCFS basis (no cancellation) using circular queue.
