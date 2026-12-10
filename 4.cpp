#include <iostream>
using namespace std;

struct MinMax {
    float minVal;
    float maxVal;
};

void swapFloat(float &a, float &b) {
    float temp = a;
    a = b;
    b = temp;
}

void displayArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

MinMax findMinMax(float arr[], int low, int high) {
    MinMax result;
    if (low == high) {
        result.minVal = arr[low];
        result.maxVal = arr[low];
        return result;
    }
    if (high == low + 1) {
        if (arr[low] < arr[high]) {
            result.minVal = arr[low];
            result.maxVal = arr[high];
        } else {
            result.minVal = arr[high];
            result.maxVal = arr[low];
        }
        return result;
    }

    int mid = (low + high) / 2;
    MinMax left = findMinMax(arr, low, mid);
    MinMax right = findMinMax(arr, mid + 1, high);

    result.minVal = (left.minVal < right.minVal) ? left.minVal : right.minVal;
    result.maxVal = (left.maxVal > right.maxVal) ? left.maxVal : right.maxVal;
    return result;
}

int partition(float arr[], int low, int high, int n, int &pass, int &comp, int &swaps) {
    float pivot = arr[low];
    int i = low + 1;
    int j = high;

    while (i <= j) {
        while (i <= high && arr[i] <= pivot) {
            comp++;
            i++;
        }
        while (j > low && arr[j] > pivot) {
            comp++;
            j--;
        }
        if (i < j) {
            swapFloat(arr[i], arr[j]);
            swaps++;
        }
    }
    swapFloat(arr[low], arr[j]);
    swaps++;

    cout << "Pass " << pass << " (pivot = " << pivot << "): ";
    displayArray(arr, n);
    pass++;
    return j;
}

void quickSort(float arr[], int low, int high, int n, int &pass, int &comp, int &swaps) {
    if (low < high) {
        int p = partition(arr, low, high, n, pass, comp, swaps);
        quickSort(arr, low, p - 1, n, pass, comp, swaps);
        quickSort(arr, p + 1, high, n, pass, comp, swaps);
    }
}

int main() {
    int n;
    float marks[100];

    cout << "Enter number of students (max 100): ";
    cin >> n;

    if (n <= 0 || n > 100) {
        cout << "Invalid number of students!\n";
        return 0;
    }

    cout << "Enter marks of " << n << " students:\n";
    for (int i = 0; i < n; i++) {
        cin >> marks[i];
    }

    MinMax mm = findMinMax(marks, 0, n - 1);
    cout << "\nUsing Divide and Conquer (Recursive):\n";
    cout << "Minimum Marks = " << mm.minVal << endl;
    cout << "Maximum Marks = " << mm.maxVal << endl;

    cout << "\nInitial Marks: ";
    displayArray(marks, n);

    int pass = 1, comp = 0, swaps = 0;
    cout << "\nQuick Sort Pass-by-Pass Analysis:\n";
    quickSort(marks, 0, n - 1, n, pass, comp, swaps);

    cout << "\nSorted Marks (Ascending): ";
    displayArray(marks, n);

    cout << "\nAnalysis:\n";
    cout << "Total Partition Passes: " << (pass - 1) << endl;
    cout << "Total Comparisons: " << comp << endl;
    cout << "Total Swaps: " << swaps << endl;
    cout << "Best / Average Case Time Complexity: O(n log n)\n";
    cout << "Worst Case Time Complexity: O(n^2)\n";

    return 0;
}

// A1 Q4 (Unit I - Arrays): Sort n student marks using Quick Sort (pass-by-pass, no built-ins) and find Min/Max recursively using Divide and Conquer.
