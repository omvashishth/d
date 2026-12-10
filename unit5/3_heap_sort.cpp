#include <iostream>
using namespace std;

long long comparisons = 0;
long long swaps = 0;

void printArray(const int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n";
}

void swapVals(int& a, int& b) {
    int t = a;
    a = b;
    b = t;
    swaps++;
}

void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n) {
        comparisons++;
        if (arr[left] > arr[largest]) largest = left;
    }
    if (right < n) {
        comparisons++;
        if (arr[right] > arr[largest]) largest = right;
    }

    if (largest != i) {
        swapVals(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(int arr[], int n) {
    // Step 1: Build Max Heap
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }
    cout << "\nAfter building Max Heap: ";
    printArray(arr, n);

    // Step 2: Extract elements one by one
    int pass = 1;
    for (int i = n - 1; i > 0; i--) {
        swapVals(arr[0], arr[i]);
        heapify(arr, i, 0);
        cout << "Pass " << pass++ << " (heap size " << i << "): ";
        printArray(arr, n);
    }
}

int main() {
    int n;
    cout << "Enter number of integers: ";
    cin >> n;
    if (n <= 0) {
        cout << "Invalid size.\n";
        return 0;
    }

    int* arr = new int[n];
    cout << "Enter " << n << " integers:\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << "\nOriginal Array: ";
    printArray(arr, n);

    heapSort(arr, n);

    cout << "\nSorted Array (Ascending): ";
    printArray(arr, n);
    cout << "Total Comparisons: " << comparisons << "\n";
    cout << "Total Swaps: " << swaps << "\n";

    delete[] arr;
    return 0;
}
