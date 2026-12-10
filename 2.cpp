#include <iostream>
using namespace std;

void displayMatrix(const int m[10][10], int r, int c) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) cout << m[i][j] << "\t";
        cout << "\n";
    }
}

void displayTriplet(const int sp[50][3]) {
    int n = sp[0][2];
    cout << "Row\tCol\tVal\n";
    for (int i = 0; i <= n; i++) {
        cout << sp[i][0] << "\t" << sp[i][1] << "\t" << sp[i][2] << "\n";
    }
}

void simpleTranspose(const int a[50][3], int b[50][3]) {
    int rows = a[0][0], cols = a[0][1], n = a[0][2];
    b[0][0] = cols;
    b[0][1] = rows;
    b[0][2] = n;
    int k = 1;
    for (int c = 0; c < cols; c++) {
        for (int i = 1; i <= n; i++) {
            if (a[i][1] == c) {
                b[k][0] = a[i][1];
                b[k][1] = a[i][0];
                b[k][2] = a[i][2];
                k++;
            }
        }
    }
}

int main() {
    int r, c, m[10][10], sp[50][3], tr[50][3];
    int zeros = 0, k = 1;

    cout << "Enter rows and cols: ";
    cin >> r >> c;
    cout << "Enter matrix:\n";
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cin >> m[i][j];
            if (m[i][j] == 0) zeros++;
            else {
                sp[k][0] = i;
                sp[k][1] = j;
                sp[k][2] = m[i][j];
                k++;
            }
        }
    }

    cout << "\nOriginal Matrix:\n";
    displayMatrix(m, r, c);

    if (zeros > (r * c) / 2) cout << "\nMatrix is Sparse.\n";
    else cout << "\nMatrix is NOT Sparse.\n";

    sp[0][0] = r;
    sp[0][1] = c;
    sp[0][2] = k - 1;

    cout << "\nCompact Representation:\n";
    displayTriplet(sp);

    simpleTranspose(sp, tr);
    cout << "\nSimple Transpose:\n";
    displayTriplet(tr);

    return 0;
}
