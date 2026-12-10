#include <iostream>
using namespace std;

int q[50], front = -1, rear = -1, n;

void placeOrder(int id) {
    if ((rear + 1) % n == front) {
        cout << "Queue full. Cannot accept more orders.\n";
        return;
    }
    if (front == -1) {
        front = 0;
    }
    rear = (rear + 1) % n;
    q[rear] = id;
    cout << "Order " << id << " placed.\n";
}

void serveOrder() {
    if (front == -1) {
        cout << "No pending orders.\n";
        return;
    }
    cout << "Served Order " << q[front] << "\n";
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % n;
    }
}

void display() {
    if (front == -1) {
        cout << "No orders.\n";
        return;
    }
    int i = front;
    while (true) {
        cout << q[i] << " ";
        if (i == rear) break;
        i = (i + 1) % n;
    }
    cout << "\n";
}

int main() {
    cout << "Enter max orders (n): ";
    cin >> n;
    if (n <= 0 || n > 50) return 0;

    int ch, id = 1;
    do {
        cout << "\n1.Place Order 2.Serve Order 3.Display 0.Exit: ";
        cin >> ch;
        if (ch == 1) {
            placeOrder(id);
            id++;
        } else if (ch == 2) {
            serveOrder();
        } else if (ch == 3) {
            display();
        }
    } while (ch != 0);
    return 0;
}
