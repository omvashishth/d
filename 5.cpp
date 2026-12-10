#include <iostream>
using namespace std;

struct Employee {
    char name[50];
    float height;
    float weight;
    float avg;
};

void merge(Employee arr[], int low, int mid, int high, int &comp) {
    Employee temp[100];
    int i = low;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= high) {
        comp++;
        if (arr[i].avg <= arr[j].avg) {
            temp[k] = arr[i];
            i++;
        } else {
            temp[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i <= mid) {
        temp[k] = arr[i];
        i++;
        k++;
    }

    while (j <= high) {
        temp[k] = arr[j];
        j++;
        k++;
    }

    for (int p = 0; p < k; p++) {
        arr[low + p] = temp[p];
    }
}

void mergeSort(Employee arr[], int low, int high, int &comp) {
    if (low < high) {
        int mid = (low + high) / 2;
        mergeSort(arr, low, mid, comp);
        mergeSort(arr, mid + 1, high, comp);
        merge(arr, low, mid, high, comp);
    }
}

int main() {
    int n;
    Employee emp[100];

    cout << "Enter number of employees (max 100): ";
    cin >> n;

    if (n <= 0 || n > 100) {
        cout << "Invalid number of employees!\n";
        return 0;
    }

    for (int i = 0; i < n; i++) {
        cout << "\nEmployee " << (i + 1) << " Name: ";
        cin >> emp[i].name;
        cout << "Height: ";
        cin >> emp[i].height;
        cout << "Weight: ";
        cin >> emp[i].weight;
        emp[i].avg = (emp[i].height + emp[i].weight) / 2.0f;
    }

    int comp = 0;
    mergeSort(emp, 0, n - 1, comp);

    cout << "\nSorted Employees (by Average of Height and Weight):\n";
    cout << "Name\tHeight\tWeight\tAverage\n";
    for (int i = 0; i < n; i++) {
        cout << emp[i].name << "\t" << emp[i].height << "\t" << emp[i].weight << "\t" << emp[i].avg << endl;
    }

    cout << "\n--- Time Complexity Analysis ---\n";
    cout << "Observed Comparisons: " << comp << endl;
    cout << "Best Case: O(n log n)\n";
    cout << "Average Case: O(n log n)\n";
    cout << "Worst Case: O(n log n)\n";
    cout << "Justification: Merge Sort always divides the list into two equal halves (log2(n) levels)\n";
    cout << "and merges sorted halves in linear O(n) time per level. Therefore, unlike O(n^2) methods\n";
    cout << "such as Bubble or Insertion Sort, it guarantees O(n log n) time even in the worst case.\n";

    return 0;
}

// A1 Q5 (Unit I - Arrays): Arrange employees by average of height and weight using Merge Sort; analyze time complexity and justify.
