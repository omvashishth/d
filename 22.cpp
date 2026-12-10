#include <iostream>
using namespace std;

struct MaxHeap {
    int arr[100];
    int size;
};

void initHeap(MaxHeap &h) {
    h.size = 0;
}

void swapInt(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

void insertElement(MaxHeap &h, int val) {
    if (h.size >= 100) {
        cout << "Heap is full!\n";
        return;
    }
    int i = h.size;
    h.arr[i] = val;
    h.size++;

    while (i > 0) {
        int parent = (i - 1) / 2;
        if (h.arr[i] > h.arr[parent]) {
            swapInt(h.arr[i], h.arr[parent]);
            i = parent;
        } else {
            break;
        }
    }
    cout << val << " inserted into Max Heap.\n";
}

void deleteRoot(MaxHeap &h) {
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
        int largest = i;

        if (left < h.size && h.arr[left] > h.arr[largest]) {
            largest = left;
        }
        if (right < h.size && h.arr[right] > h.arr[largest]) {
            largest = right;
        }
        if (largest != i) {
            swapInt(h.arr[i], h.arr[largest]);
            i = largest;
        } else {
            break;
        }
    }
    cout << "Deleted root element: " << rootVal << endl;
}

void displayHeap(MaxHeap &h) {
    if (h.size == 0) {
        cout << "Heap is empty!\n";
        return;
    }
    cout << "Max Heap elements: ";
    for (int i = 0; i < h.size; i++) {
        cout << h.arr[i] << " ";
    }
    cout << endl;
}

void findMax(MaxHeap &h) {
    if (h.size == 0) {
        cout << "Heap is empty!\n";
        return;
    }
    cout << "Maximum element = " << h.arr[0] << endl;
}

int main() {
    MaxHeap h;
    initHeap(h);

    int choice, val;
    do {
        cout << "\n--- Max Heap Menu ---\n";
        cout << "1. Insert Element\n";
        cout << "2. Delete Root Element\n";
        cout << "3. Display Heap Elements\n";
        cout << "4. Find Maximum Element\n";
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
                findMax(h);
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

// A7 Q1 (Unit V - Heap): Menu-driven Max Heap using array: insert, delete root, display, find maximum.
