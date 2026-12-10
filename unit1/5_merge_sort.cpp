#include <iostream>
#include <string>
using namespace std;

struct Employee {
    int id;
    string name;
    double height;
    double weight;
    double average() const {
        return (height + weight) / 2.0;
    }
};

long long comparisons = 0;

void mergeArrays(Employee arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Employee* L = new Employee[n1];
    Employee* R = new Employee[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        comparisons++;
        if (L[i].average() <= R[j].average()) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSort(Employee arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        mergeArrays(arr, left, mid, right);
    }
}

int main() {
    int n;
    cout << "Enter number of employees: ";
    cin >> n;
    if (n <= 0) {
        cout << "Invalid count.\n";
        return 0;
    }

    Employee* emp = new Employee[n];
    for (int i = 0; i < n; i++) {
        cout << "\nEmployee " << (i + 1) << " ID, Name, Height, Weight: ";
        cin >> emp[i].id >> emp[i].name >> emp[i].height >> emp[i].weight;
    }

    mergeSort(emp, 0, n - 1);

    cout << "\nSorted Employees by Average(Height, Weight):\n";
    cout << "ID\tName\tHeight\tWeight\tAverage\n";
    cout << "-----------------------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << emp[i].id << "\t" << emp[i].name << "\t"
             << emp[i].height << "\t" << emp[i].weight << "\t"
             << emp[i].average() << "\n";
    }

    cout << "\nTotal comparisons made: " << comparisons << "\n";
    cout << "Time Complexity Analysis:\n";
    cout << "- Best, Average, and Worst Case: O(n log n)\n";
    cout << "- Space Complexity: O(n)\n";
    cout << "- Justification: Merge Sort divides the list into halves (log n levels) and merges\n"
         << "  sorted sublists in linear O(n) time per level, guaranteeing O(n log n) even in\n"
         << "  worst-case inputs—making it much faster than O(n^2) sorts for large employee lists.\n";

    delete[] emp;
    return 0;
}
