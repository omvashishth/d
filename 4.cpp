#include <iostream>
using namespace std;

int pass = 0;

void printArr(const float a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
    cout << "\n";
}

int partition(float a[], int low, int high, int n) {
    float pivot = a[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (a[j] <= pivot) {
            i++;
            float temp = a[i];
            a[i] = a[j];
            a[j] = temp;
        }
    }
    float temp = a[i + 1];
    a[i + 1] = a[high];
    a[high] = temp;

    pass++;
    cout << "Pass " << pass << ": ";
    printArr(a, n);
    return i + 1;
}

void quickSort(float a[], int low, int high, int n) {
    if (low < high) {
        int pi = partition(a, low, high, n);
        quickSort(a, low, pi - 1, n);
        quickSort(a, pi + 1, high, n);
    }
}

void minMax(const float a[], int low, int high, float &mn, float &mx) {
    if (low == high) {
        mn = a[low];
        mx = a[low];
        return;
    }
    int mid = (low + high) / 2;
    float mn1, mx1, mn2, mx2;
    minMax(a, low, mid, mn1, mx1);
    minMax(a, mid + 1, high, mn2, mx2);

    if (mn1 < mn2) mn = mn1;
    else mn = mn2;

    if (mx1 > mx2) mx = mx1;
    else mx = mx2;
}

int main() {
    int n;
    float a[50], mn, mx;
    cout << "Enter number of students: ";
    cin >> n;
    if (n <= 0 || n > 50) return 0;

    cout << "Enter marks:\n";
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    minMax(a, 0, n - 1, mn, mx);
    cout << "Min = " << mn << ", Max = " << mx << "\n\n";

    quickSort(a, 0, n - 1, n);
    cout << "\nSorted Marks: ";
    printArr(a, n);
    return 0;
}
