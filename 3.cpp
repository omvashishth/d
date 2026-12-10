#include <iostream>
using namespace std;

struct Element {
    int row;
    int col;
    int val;
};

void displayTriplet(Element sp[]) {
    int terms = sp[0].val;
    cout << "\nRow\tCol\tValue\n";
    for (int i = 0; i <= terms; i++) {
        cout << sp[i].row << "\t" << sp[i].col << "\t" << sp[i].val << endl;
    }
}

void fastTranspose(Element sp[], Element trans[]) {
    int rows = sp[0].row;
    int cols = sp[0].col;
    int terms = sp[0].val;

    trans[0].row = cols;
    trans[0].col = rows;
    trans[0].val = terms;

    if (terms == 0) {
        return;
    }

    int rowTerms[20];
    int startingPos[20];

    for (int i = 0; i < cols; i++) {
        rowTerms[i] = 0;
    }
    for (int i = 1; i <= terms; i++) {
        rowTerms[sp[i].col]++;
    }

    startingPos[0] = 1;
    for (int i = 1; i < cols; i++) {
        startingPos[i] = startingPos[i - 1] + rowTerms[i - 1];
    }

    for (int i = 1; i <= terms; i++) {
        int pos = startingPos[sp[i].col];
        startingPos[sp[i].col]++;
        trans[pos].row = sp[i].col;
        trans[pos].col = sp[i].row;
        trans[pos].val = sp[i].val;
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

    int nonZero = 0;
    cout << "Enter matrix elements:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> mat[i][j];
            if (mat[i][j] != 0) {
                nonZero++;
            }
        }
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

    cout << "\nOriginal Sparse Matrix (Triplet Form):";
    displayTriplet(sp);

    fastTranspose(sp, trans);
    cout << "\nFast Transpose (Triplet Form):";
    displayTriplet(trans);

    return 0;
}

// A1 Q3 (Unit I - Arrays): Compute the fast transpose of a sparse matrix using its compact (triplet) representation.
