#include <iostream>
using namespace std;

struct MinHeap {
    int arr[100];
    int size;
};

void initHeap(MinHeap &h) {
    h.size = 0;
}

void swapInt(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

void insertElement(MinHeap &h, int val) {
    if (h.size >= 100) {
        cout << "Heap is full!\n";
        return;
    }
    int i = h.size;
    h.arr[i] = val;
    h.size++;

    while (i > 0) {
        int parent = (i - 1) / 2;
        if (h.arr[i] < h.arr[parent]) {
            swapInt(h.arr[i], h.arr[parent]);
            i = parent;
        } else {
            break;
        }
    }
    cout << val << " inserted into Min Heap.\n";
}

void deleteRoot(MinHeap &h) {
    if (h.size == 0) {
        cout << "Heap is empty!\n";
        return;
    }
    int rootVal = h.arr[0];
    h.arr[0] = h.arr[h.size - 1];
    h.size--;

    int i = 0;
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < h.size && h.arr[left] < h.arr[smallest]) {
            smallest = left;
        }
        if (right < h.size && h.arr[right] < h.arr[smallest]) {
            smallest = right;
        }
        if (smallest != i) {
            swapInt(h.arr[i], h.arr[smallest]);
            i = smallest;
        } else {
            break;
        }
    }
    cout << "Deleted root element: " << rootVal << endl;
}

void displayHeap(MinHeap &h) {
    if (h.size == 0) {
        cout << "Heap is empty!\n";
        return;
    }
    cout << "Min Heap elements: ";
    for (int i = 0; i < h.size; i++) {
        cout << h.arr[i] << " ";
    }
    cout << endl;
}

void findMaxAndMin(MinHeap &h) {
    if (h.size == 0) {
        cout << "Heap is empty!\n";
        return;
    }
    int maxVal = h.arr[0];
    for (int i = 1; i < h.size; i++) {
        if (h.arr[i] > maxVal) {
            maxVal = h.arr[i];
        }
    }
    cout << "Minimum element (root) = " << h.arr[0] << endl;
    cout << "Maximum element in Min Heap = " << maxVal << endl;
}

int main() {
    MinHeap h;
    initHeap(h);

    int choice, val;
    do {
        cout << "\n--- Min Heap Menu ---\n";
        cout << "1. Insert Element\n";
        cout << "2. Delete Root Element\n";
        cout << "3. Display Heap Elements\n";
        cout << "4. Find Maximum (and Minimum) Element\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> val;
                insertElement(h, val);
                break;
            case 2:
                deleteRoot(h);
                break;
            case 3:
                displayHeap(h);
                break;
            case 4:
                findMaxAndMin(h);
                break;
            case 5:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}

// A7 Q2 (Unit V - Heap): Menu-driven Min Heap using array: insert, delete root, display, find maximum (and minimum).
