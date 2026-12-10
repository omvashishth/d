#include <iostream>
using namespace std;

int h[100], n = 0;

void insertVal(int val) {
    h[n] = val;
    int i = n++;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[i] > h[p]) {
            int t = h[i]; h[i] = h[p]; h[p] = t;
            i = p;
        } else break;
    }
}

void deleteRoot() {
    if (n == 0) { cout << "Empty.\n"; return; }
    cout << "Deleted: " << h[0] << "\n";
    h[0] = h[--n];
    int i = 0;
    while (true) {
        int big = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && h[l] > h[big]) big = l;
        if (r < n && h[r] > h[big]) big = r;
        if (big != i) {
            int t = h[i]; h[i] = h[big]; h[big] = t;
            i = big;
        } else break;
    }
}

void display() {
    for (int i = 0; i < n; i++) cout << h[i] << " ";
    cout << "\n";
}

int main() {
    int ch, val;
    do {
        cout << "\n1.Insert 2.Delete Root 3.Display 4.Find Max 0.Exit: ";
        cin >> ch;
        if (ch == 1) { cin >> val; insertVal(val); }
        else if (ch == 2) deleteRoot();
        else if (ch == 3) display();
        else if (ch == 4 && n > 0) cout << "Max = " << h[0] << "\n";
    } while (ch != 0);
    return 0;
}
