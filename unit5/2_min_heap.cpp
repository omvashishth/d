#include <iostream>
using namespace std;

const int MAX_SIZE = 100;

class MinHeap {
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
            if (arr[idx] < arr[parent]) {
                swapVals(arr[idx], arr[parent]);
                idx = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int idx) {
        while (true) {
            int smallest = idx;
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;

            if (left < size && arr[left] < arr[smallest]) smallest = left;
            if (right < size && arr[right] < arr[smallest]) smallest = right;

            if (smallest != idx) {
                swapVals(arr[idx], arr[smallest]);
                idx = smallest;
            } else {
                break;
            }
        }
    }

public:
    MinHeap() : size(0) {}

    void insert(int val) {
        if (size >= MAX_SIZE) {
            cout << "Heap overflow!\n";
            return;
        }
        arr[size] = val;
        heapifyUp(size);
        size++;
        cout << "Inserted " << val << " into Min Heap.\n";
    }

    void deleteRoot() {
        if (size == 0) {
            cout << "Heap is empty!\n";
            return;
        }
        cout << "Deleted root (min element): " << arr[0] << "\n";
        arr[0] = arr[size - 1];
        size--;
        if (size > 0) heapifyDown(0);
    }

    void display() const {
        if (size == 0) {
            cout << "Heap is empty.\n";
            return;
        }
        cout << "Min Heap elements: ";
        for (int i = 0; i < size; i++) {
            cout << arr[i] << " ";
        }
        cout << "\n";
    }

    void findMin() const {
        if (size == 0) {
            cout << "Heap is empty.\n";
            return;
        }
        cout << "Minimum element (root): " << arr[0] << "\n";
    }

    void findMax() const {
        if (size == 0) {
            cout << "Heap is empty.\n";
            return;
        }
        // In a Min Heap, maximum lies among leaf nodes: indices [size/2 .. size-1]
        int maxVal = arr[size / 2];
        for (int i = size / 2 + 1; i < size; i++) {
            if (arr[i] > maxVal) maxVal = arr[i];
        }
        cout << "Maximum element in Min Heap: " << maxVal << "\n";
    }
};

int main() {
    MinHeap heap;
    int choice, val;

    do {
        cout << "\n--- Min Heap Menu ---\n";
        cout << "1. Insert Element\n";
        cout << "2. Delete Root Element\n";
        cout << "3. Display Heap Elements\n";
        cout << "4. Find Maximum Element\n";
        cout << "5. Find Minimum Element (Root)\n";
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
            case 5:
                heap.findMin();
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
