#include <iostream>
using namespace std;

void showTriplet(const int sp[50][3]) {
    int n = sp[0][2];
    cout << "Row\tCol\tVal\n";
    for (int i = 0; i <= n; i++) {
        cout << sp[i][0] << "\t" << sp[i][1] << "\t" << sp[i][2] << "\n";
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
            if (m[i][j] == 0) {
                zeros++;
            } else {
                sp[k][0] = i;
                sp[k][1] = j;
                sp[k][2] = m[i][j];
                k++;
            }
        }
    }

    if (zeros > (r * c) / 2) {
        cout << "Matrix is Sparse\n";
    } else {
        cout << "Matrix is Not Sparse\n";
    }

    sp[0][0] = r;
    sp[0][1] = c;
    sp[0][2] = k - 1;

    cout << "\nCompact Triplet:\n";
    showTriplet(sp);

    tr[0][0] = c;
    tr[0][1] = r;
    tr[0][2] = sp[0][2];
    int p = 1;
    for (int col = 0; col < c; col++) {
        for (int i = 1; i <= sp[0][2]; i++) {
            if (sp[i][1] == col) {
                tr[p][0] = sp[i][1];
                tr[p][1] = sp[i][0];
                tr[p][2] = sp[i][2];
                p++;
            }
        }
    }

    cout << "\nSimple Transpose:\n";
    showTriplet(tr);
    return 0;
}
