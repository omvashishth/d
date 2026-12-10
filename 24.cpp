#include <iostream>
using namespace std;

int cmp = 0, swaps = 0;

void printArr(int a[], int n) {
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << "\n";
}

void heapify(int a[], int n, int i) {
    int big = i, l = 2 * i + 1, r = 2 * i + 2;
    if (l < n) { cmp++; if (a[l] > a[big]) big = l; }
    if (r < n) { cmp++; if (a[r] > a[big]) big = r; }
    if (big != i) {
        int t = a[i]; a[i] = a[big]; a[big] = t;
        swaps++;
        heapify(a, n, big);
    }
}

void heapSort(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) heapify(a, n, i);
    cout << "Max Heap: "; printArr(a, n);

    for (int i = n - 1; i > 0; i--) {
        int t = a[0]; a[0] = a[i]; a[i] = t;
        swaps++;
        heapify(a, i, 0);
        cout << "Pass: "; printArr(a, n);
    }
}

int main() {
    int n, a[50];
    cout << "Enter n: ";
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];

    heapSort(a, n);
    cout << "Sorted: "; printArr(a, n);
    cout << "Comparisons = " << cmp << ", Swaps = " << swaps << "\n";
    return 0;
}
