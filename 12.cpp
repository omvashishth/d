#include <iostream>
using namespace std;

struct PriceNode {
    int price;
    PriceNode* next;
};

class StockTracker {
private:
    PriceNode* topNode;

public:
    StockTracker() : topNode(nullptr) {}

    ~StockTracker() {
        while (!isEmpty()) {
            remove();
        }
    }

    bool isEmpty() const {
        return topNode == nullptr;
    }

    void record(int price) {
        PriceNode* node = new PriceNode{price, topNode};
        topNode = node;
        cout << "Recorded stock price: " << price << "\n";
    }

    int remove() {
        if (isEmpty()) {
            cout << "No prices recorded (stack empty).\n";
            return -1;
        }
        PriceNode* temp = topNode;
        int val = temp->price;
        topNode = topNode->next;
        delete temp;
        return val;
    }

    int latest() const {
        if (isEmpty()) {
            cout << "No prices recorded.\n";
            return -1;
        }
        return topNode->price;
    }

    void display() const {
        if (isEmpty()) {
            cout << "History is empty.\n";
            return;
        }
        cout << "Price History (latest -> oldest): ";
        PriceNode* curr = topNode;
        while (curr) {
            cout << curr->price << " ";
            curr = curr->next;
        }
        cout << "\n";
    }
};

int main() {
    StockTracker tracker;
    int choice, price;

    do {
        cout << "\n--- Stock Price Tracker (Linked Stack) ---\n";
        cout << "1. record(price)\n";
        cout << "2. remove() [pop latest]\n";
        cout << "3. latest() [peek]\n";
        cout << "4. isEmpty()\n";
        cout << "5. Display History\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter stock price (integer): ";
                cin >> price;
                tracker.record(price);
                break;
            case 2: {
                int removed = tracker.remove();
                if (removed != -1) cout << "Removed price: " << removed << "\n";
                break;
            }
            case 3: {
                int p = tracker.latest();
                if (p != -1) cout << "Latest price: " << p << "\n";
                break;
            }
            case 4:
                cout << (tracker.isEmpty() ? "Stack is EMPTY.\n" : "Stack is NOT empty.\n");
                break;
            case 5:
                tracker.display();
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
