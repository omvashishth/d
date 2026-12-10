#include <iostream>
using namespace std;

int h[100], n = 0;

void insertVal(int val) {
    h[n] = val;
    int i = n++;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[i] < h[p]) {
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
        int sm = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && h[l] < h[sm]) sm = l;
        if (r < n && h[r] < h[sm]) sm = r;
        if (sm != i) {
            int t = h[i]; h[i] = h[sm]; h[sm] = t;
            i = sm;
        } else break;
    }
}

void findMax() {
    if (n == 0) return;
    int mx = h[0];
    for (int i = 1; i < n; i++) if (h[i] > mx) mx = h[i];
    cout << "Max = " << mx << "\n";
}

void display() {
    for (int i = 0; i < n; i++) cout << h[i] << " ";
    cout << "\n";
}

int main() {
    int ch, val;
    do {
        cout << "\n1.Insert 2.Delete Root 3.Display 4.Find Max 5.Find Min 0.Exit: ";
        cin >> ch;
        if (ch == 1) { cin >> val; insertVal(val); }
        else if (ch == 2) deleteRoot();
        else if (ch == 3) display();
        else if (ch == 4) findMax();
        else if (ch == 5 && n > 0) cout << "Min = " << h[0] << "\n";
    } while (ch != 0);
    return 0;
}
