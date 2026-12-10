#include <iostream>
using namespace std;

int passCount = 0;

void printArray(const float arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n";
}

void swapVals(float& a, float& b) {
    float temp = a;
    a = b;
    b = temp;
}

int partitionArr(float arr[], int low, int high, int n) {
    float pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swapVals(arr[i], arr[j]);
        }
    }
    swapVals(arr[i + 1], arr[high]);

    passCount++;
    cout << "Pass " << passCount << " (pivot=" << pivot << "): ";
    printArray(arr, n);

    return i + 1;
}

void quickSort(float arr[], int low, int high, int n) {
    if (low < high) {
        int pi = partitionArr(arr, low, high, n);
        quickSort(arr, low, pi - 1, n);
        quickSort(arr, pi + 1, high, n);
    }
}

void findMinMax(const float arr[], int low, int high, float& minVal, float& maxVal) {
    if (low == high) {
        minVal = maxVal = arr[low];
        return;
    }
    if (high == low + 1) {
        if (arr[low] < arr[high]) {
            minVal = arr[low];
            maxVal = arr[high];
        } else {
            minVal = arr[high];
            maxVal = arr[low];
        }
        return;
    }

    int mid = low + (high - low) / 2;
    float min1, max1, min2, max2;
    findMinMax(arr, low, mid, min1, max1);
    findMinMax(arr, mid + 1, high, min2, max2);

    minVal = (min1 < min2) ? min1 : min2;
    maxVal = (max1 > max2) ? max1 : max2;
}

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;
    if (n <= 0) {
        cout << "Invalid count.\n";
        return 0;
    }

    float* marks = new float[n];
    cout << "Enter marks of " << n << " students:\n";
    for (int i = 0; i < n; i++) {
        cin >> marks[i];
    }

    float minMark, maxMark;
    findMinMax(marks, 0, n - 1, minMark, maxMark);
    cout << "\n[Divide & Conquer] Minimum Marks: " << minMark
         << ", Maximum Marks: " << maxMark << "\n\n";

    cout << "Initial Array: ";
    printArray(marks, n);

    quickSort(marks, 0, n - 1, n);

    cout << "\nSorted Marks (Ascending): ";
    printArray(marks, n);
    cout << "Total partition passes: " << passCount << "\n";
    cout << "Analysis: Average/Best Time = O(n log n), Worst Time = O(n^2) when already sorted with end pivot.\n";

    delete[] marks;
    return 0;
}
