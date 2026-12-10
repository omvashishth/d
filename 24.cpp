#include <iostream>
using namespace std;

struct HeapData {
    int arr[100];
    int n;
    int comp;
    int swaps;
};

void swapInt(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

void displayArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void heapify(HeapData &h, int size, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size) {
        h.comp++;
        if (h.arr[left] > h.arr[largest]) {
            largest = left;
        }
    }
    if (right < size) {
        h.comp++;
        if (h.arr[right] > h.arr[largest]) {
            largest = right;
        }
    }

    if (largest != i) {
        swapInt(h.arr[i], h.arr[largest]);
        h.swaps++;
        heapify(h, size, largest);
    }
}

void buildMaxHeap(HeapData &h) {
    for (int i = h.n / 2 - 1; i >= 0; i--) {
        heapify(h, h.n, i);
    }
}

void heapSort(HeapData &h) {
    buildMaxHeap(h);
    cout << "\nAfter Building Max Heap: ";
    displayArray(h.arr, h.n);

    cout << "\nIntermediate Heap after each pass:\n";
    int pass = 1;
    for (int i = h.n - 1; i > 0; i--) {
        swapInt(h.arr[0], h.arr[i]);
        h.swaps++;
        heapify(h, i, 0);
        cout << "Pass " << pass << ": ";
        displayArray(h.arr, h.n);
        pass++;
    }
}

int main() {
    HeapData h;
    h.comp = 0;
    h.swaps = 0;

    cout << "Enter number of integers (max 100): ";
    cin >> h.n;
    if (h.n <= 0 || h.n > 100) {
        cout << "Invalid size!\n";
        return 0;
    }

    cout << "Enter " << h.n << " integers:\n";
    for (int i = 0; i < h.n; i++) {
        cin >> h.arr[i];
    }

    heapSort(h);

    cout << "\nSorted List (Ascending): ";
    displayArray(h.arr, h.n);
    cout << "Total Comparisons: " << h.comp << endl;
    cout << "Total Swaps: " << h.swaps << endl;

    return 0;
}

// A7 Q3 (Unit V - Heap): Heap Sort on integers: build Max Heap, perform Heap Sort, display intermediate passes, count comparisons and swaps.
