#include <iostream>
using namespace std;

void showTriplet(const int sp[50][3]) {
    int n = sp[0][2];
    cout << "Row\tCol\tVal\n";
    for (int i = 0; i <= n; i++) {
        cout << sp[i][0] << "\t" << sp[i][1] << "\t" << sp[i][2] << "\n";
    }
}

void fastTranspose(const int a[50][3], int b[50][3]) {
    int cols = a[0][1];
    int n = a[0][2];
    int total[20] = {0};
    int index[20] = {0};

    b[0][0] = cols;
    b[0][1] = a[0][0];
    b[0][2] = n;

    if (n == 0) return;

    for (int i = 1; i <= n; i++) {
        int col = a[i][1];
        total[col]++;
    }

    index[0] = 1;
    for (int i = 1; i < cols; i++) {
        index[i] = index[i - 1] + total[i - 1];
    }

    for (int i = 1; i <= n; i++) {
        int col = a[i][1];
        int pos = index[col];
        index[col]++;

        b[pos][0] = a[i][1];
        b[pos][1] = a[i][0];
        b[pos][2] = a[i][2];
    }
}

int main() {
    int r, c, n, a[50][3], b[50][3];
    cout << "Enter rows, cols and non-zero terms: ";
    cin >> r >> c >> n;

    a[0][0] = r;
    a[0][1] = c;
    a[0][2] = n;

    cout << "Enter (row col val):\n";
    for (int i = 1; i <= n; i++) {
        cin >> a[i][0] >> a[i][1] >> a[i][2];
    }

    cout << "\nOriginal Triplet:\n";
    showTriplet(a);

    fastTranspose(a, b);
    cout << "\nFast Transpose:\n";
    showTriplet(b);

    return 0;
}
