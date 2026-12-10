#include <iostream>
using namespace std;

struct Element {
    int row;
    int col;
    int val;
};

void displayTriplet(Element sp[]) {
    int total = sp[0].val;
    cout << "\nRow\tCol\tValue\n";
    for (int i = 0; i <= total; i++) {
        cout << sp[i].row << "\t" << sp[i].col << "\t" << sp[i].val << endl;
    }
}

void simpleTranspose(Element sp[], Element trans[]) {
    int rows = sp[0].row;
    int cols = sp[0].col;
    int terms = sp[0].val;

    trans[0].row = cols;
    trans[0].col = rows;
    trans[0].val = terms;

    int k = 1;
    for (int c = 0; c < cols; c++) {
        for (int i = 1; i <= terms; i++) {
            if (sp[i].col == c) {
                trans[k].row = sp[i].col;
                trans[k].col = sp[i].row;
                trans[k].val = sp[i].val;
                k++;
            }
        }
    }
}

int main() {
    int rows, cols;
    int mat[20][20];
    Element sp[100], trans[100];

    cout << "Enter number of rows and columns (max 20): ";
    cin >> rows >> cols;

    if (rows <= 0 || rows > 20 || cols <= 0 || cols > 20) {
        cout << "Invalid matrix size!\n";
        return 0;
    }

    int zeroCount = 0;
    int nonZero = 0;

    cout << "Enter matrix elements:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> mat[i][j];
            if (mat[i][j] == 0) {
                zeroCount++;
            } else {
                nonZero++;
            }
        }
    }

    if (zeroCount > (rows * cols) / 2) {
        cout << "\nThe given matrix IS a Sparse Matrix.\n";
    } else {
        cout << "\nThe given matrix is NOT strictly sparse (zeros <= half), converting anyway.\n";
    }

    sp[0].row = rows;
    sp[0].col = cols;
    sp[0].val = nonZero;

    int k = 1;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (mat[i][j] != 0) {
                sp[k].row = i;
                sp[k].col = j;
                sp[k].val = mat[i][j];
                k++;
            }
        }
    }

    cout << "\nCompact (Triplet) Representation:";
    displayTriplet(sp);

    simpleTranspose(sp, trans);
    cout << "\nSimple Transpose (Triplet Representation):";
    displayTriplet(trans);

    return 0;
}

// A1 Q2 (Unit I - Arrays): Identify and store a sparse matrix using compact (triplet) representation; perform display and simple transpose.
