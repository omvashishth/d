#include <iostream>
using namespace std;

const int MAX_R = 20;
const int MAX_C = 20;
const int MAX_TERMS = 405;

struct Triplet {
    int row;
    int col;
    int val;
};

void displayMatrix(int mat[MAX_R][MAX_C], int rows, int cols) {
    cout << "\nMatrix:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << mat[i][j] << "\t";
        }
        cout << "\n";
    }
}

void displayTriplet(const Triplet t[]) {
    int nonZero = t[0].val;
    cout << "\nRow\tCol\tValue\n";
    cout << "---------------------\n";
    for (int i = 0; i <= nonZero; i++) {
        cout << t[i].row << "\t" << t[i].col << "\t" << t[i].val << "\n";
    }
}

void simpleTranspose(const Triplet a[], Triplet b[]) {
    int rows = a[0].row;
    int cols = a[0].col;
    int n = a[0].val;

    b[0].row = cols;
    b[0].col = rows;
    b[0].val = n;

    if (n > 0) {
        int currentB = 1;
        for (int c = 0; c < cols; c++) {
            for (int i = 1; i <= n; i++) {
                if (a[i].col == c) {
                    b[currentB].row = a[i].col;
                    b[currentB].col = a[i].row;
                    b[currentB].val = a[i].val;
                    currentB++;
                }
            }
        }
    }
}

int main() {
    int rows, cols;
    int mat[MAX_R][MAX_C];
    Triplet compact[MAX_TERMS], transposed[MAX_TERMS];

    cout << "Enter number of rows and columns (max 20x20): ";
    cin >> rows >> cols;

    int zeroCount = 0, nonZeroCount = 0;
    cout << "Enter matrix elements:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> mat[i][j];
            if (mat[i][j] == 0) {
                zeroCount++;
            } else {
                nonZeroCount++;
            }
        }
    }

    displayMatrix(mat, rows, cols);

    if (zeroCount <= (rows * cols) / 2) {
        cout << "\nWarning: Matrix has " << zeroCount << " zeros out of "
             << (rows * cols) << " elements (not strictly sparse), still converting to triplet.\n";
    } else {
        cout << "\nConfirmed: Matrix is a sparse matrix (" << zeroCount << "/"
             << (rows * cols) << " zeros).\n";
    }

    compact[0].row = rows;
    compact[0].col = cols;
    compact[0].val = nonZeroCount;

    int k = 1;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (mat[i][j] != 0) {
                compact[k].row = i;
                compact[k].col = j;
                compact[k].val = mat[i][j];
                k++;
            }
        }
    }

    int choice;
    do {
        cout << "\n--- Sparse Matrix Menu ---\n";
        cout << "1. Display Compact (Triplet) Representation\n";
        cout << "2. Compute & Display Simple Transpose\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                displayTriplet(compact);
                break;
            case 2:
                simpleTranspose(compact, transposed);
                cout << "\nSimple Transpose (Triplet Form):";
                displayTriplet(transposed);
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
