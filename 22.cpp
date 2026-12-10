#include <iostream>
using namespace std;

int h[100], n = 0;

void insertVal(int val) {
    h[n] = val;
    int i = n;
    n++;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[i] > h[p]) {
            int temp = h[i];
            h[i] = h[p];
            h[p] = temp;
            i = p;
        } else {
            break;
        }
    }
}

void deleteRoot() {
    if (n == 0) {
        cout << "Heap is empty\n";
        return;
    }
    cout << "Deleted: " << h[0] << "\n";
    n--;
    h[0] = h[n];
    int i = 0;
    while (true) {
        int big = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        if (l < n && h[l] > h[big]) big = l;
        if (r < n && h[r] > h[big]) big = r;
        if (big != i) {
            int temp = h[i];
            h[i] = h[big];
            h[big] = temp;
            i = big;
        } else {
            break;
        }
    }
}

void display() {
    for (int i = 0; i < n; i++) {
        cout << h[i] << " ";
    }
    cout << "\n";
}

int main() {
    int ch, val;
    do {
        cout << "\n1.Insert 2.Delete Root 3.Display 4.Find Max 0.Exit: ";
        cin >> ch;
        if (ch == 1) {
            cout << "Enter value: ";
            cin >> val;
            insertVal(val);
        } else if (ch == 2) {
            deleteRoot();
        } else if (ch == 3) {
            display();
        } else if (ch == 4 && n > 0) {
            cout << "Max = " << h[0] << "\n";
        }
    } while (ch != 0);
    return 0;
}
