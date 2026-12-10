#include <iostream>
using namespace std;

const int MAX_SIZE = 100;

class MaxHeap {
private:
    int arr[MAX_SIZE];
    int size;

    void swapVals(int& a, int& b) {
        int t = a;
        a = b;
        b = t;
    }

    void heapifyUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (arr[idx] > arr[parent]) {
                swapVals(arr[idx], arr[parent]);
                idx = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int idx) {
        while (true) {
            int largest = idx;
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;

            if (left < size && arr[left] > arr[largest]) largest = left;
            if (right < size && arr[right] > arr[largest]) largest = right;

            if (largest != idx) {
                swapVals(arr[idx], arr[largest]);
                idx = largest;
            } else {
                break;
            }
        }
    }

public:
    MaxHeap() : size(0) {}

    void insert(int val) {
        if (size >= MAX_SIZE) {
            cout << "Heap overflow!\n";
            return;
        }
        arr[size] = val;
        heapifyUp(size);
        size++;
        cout << "Inserted " << val << " into Max Heap.\n";
    }

    void deleteRoot() {
        if (size == 0) {
            cout << "Heap is empty!\n";
            return;
        }
        cout << "Deleted root (max element): " << arr[0] << "\n";
        arr[0] = arr[size - 1];
        size--;
        if (size > 0) heapifyDown(0);
    }

    void display() const {
        if (size == 0) {
            cout << "Heap is empty.\n";
            return;
        }
        cout << "Max Heap elements: ";
        for (int i = 0; i < size; i++) {
            cout << arr[i] << " ";
        }
        cout << "\n";
    }

    void findMax() const {
        if (size == 0) {
            cout << "Heap is empty.\n";
            return;
        }
        cout << "Maximum element: " << arr[0] << "\n";
    }
};

int main() {
    MaxHeap heap;
    int choice, val;

    do {
        cout << "\n--- Max Heap Menu ---\n";
        cout << "1. Insert Element\n";
        cout << "2. Delete Root Element\n";
        cout << "3. Display Heap Elements\n";
        cout << "4. Find Maximum Element\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                heap.insert(val);
                break;
            case 2:
                heap.deleteRoot();
                break;
            case 3:
                heap.display();
                break;
            case 4:
                heap.findMax();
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
