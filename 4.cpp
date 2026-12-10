#include <iostream>
using namespace std;

int pass = 0;

void printArr(int a[], int n) {
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << "\n";
}

int partitionArr(int a[], int low, int high, int n) {
    int pivot = a[high], i = low - 1;
    for (int j = low; j < high; j++) {
        if (a[j] <= pivot) {
            i++;
            int t = a[i]; a[i] = a[j]; a[j] = t;
        }
    }
    int t = a[i + 1]; a[i + 1] = a[high]; a[high] = t;

    pass++;
    cout << "Pass " << pass << ": ";
    printArr(a, n);
    return i + 1;
}

void quickSort(int a[], int low, int high, int n) {
    if (low < high) {
        int pi = partitionArr(a, low, high, n);
        quickSort(a, low, pi - 1, n);
        quickSort(a, pi + 1, high, n);
    }
}

void findMinMax(int a[], int low, int high, int &mn, int &mx) {
    if (low == high) {
        mn = mx = a[low];
        return;
    }
    if (high == low + 1) {
        if (a[low] < a[high]) { mn = a[low]; mx = a[high]; }
        else { mn = a[high]; mx = a[low]; }
        return;
    }
    int mid = (low + high) / 2;
    int mn1, mx1, mn2, mx2;
    findMinMax(a, low, mid, mn1, mx1);
    findMinMax(a, mid + 1, high, mn2, mx2);
    mn = (mn1 < mn2) ? mn1 : mn2;
    mx = (mx1 > mx2) ? mx1 : mx2;
}

int main() {
    int n, a[50];
    cout << "Enter number of students: ";
    cin >> n;
    cout << "Enter marks:\n";
    for (int i = 0; i < n; i++) cin >> a[i];

    int mn, mx;
    findMinMax(a, 0, n - 1, mn, mx);
    cout << "Min = " << mn << ", Max = " << mx << "\n\n";

    quickSort(a, 0, n - 1, n);

    cout << "\nSorted Marks: ";
    printArr(a, n);
    return 0;
}
