#include <iostream>
#include <string>
using namespace std;

struct Emp {
    string name;
    float h, w, avg;
};

void mergeArr(Emp a[], int l, int m, int r) {
    Emp L[50], R[50];
    int n1 = m - l + 1, n2 = r - m;
    for (int i = 0; i < n1; i++) L[i] = a[l + i];
    for (int j = 0; j < n2; j++) R[j] = a[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i].avg <= R[j].avg) a[k++] = L[i++];
        else a[k++] = R[j++];
    }
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];
}

void mergeSort(Emp a[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(a, l, m);
        mergeSort(a, m + 1, r);
        mergeArr(a, l, m, r);
    }
}

int main() {
    int n;
    Emp e[50];
    cout << "Enter number of employees: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Enter name, height, weight: ";
        cin >> e[i].name >> e[i].h >> e[i].w;
        e[i].avg = (e[i].h + e[i].w) / 2.0;
    }

    mergeSort(e, 0, n - 1);

    cout << "\nSorted Employees (by avg):\n";
    for (int i = 0; i < n; i++) {
        cout << e[i].name << "\t" << e[i].h << "\t" << e[i].w << "\t" << e[i].avg << "\n";
    }

    cout << "\nTime Complexity: O(n log n) in best, average and worst case.\n";
    cout << "Merge sort divides in log n steps and merges in O(n), so it is faster than O(n^2) sorts.\n";
    return 0;
}
