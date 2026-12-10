#include <iostream>
using namespace std;

const int MAX_TERMS = 200;

struct Triplet {
    int row;
    int col;
    int val;
};

void displayTriplet(const Triplet t[]) {
    int n = t[0].val;
    cout << "\nRow\tCol\tValue\n";
    cout << "---------------------\n";
    for (int i = 0; i <= n; i++) {
        cout << t[i].row << "\t" << t[i].col << "\t" << t[i].val << "\n";
    }
}

void fastTranspose(const Triplet a[], Triplet b[]) {
    int numCols = a[0].col;
    int numTerms = a[0].val;

    b[0].row = a[0].col;
    b[0].col = a[0].row;
    b[0].val = numTerms;

    if (numTerms <= 0) return;

    int* rowTerms = new int[numCols]();
    int* startingPos = new int[numCols]();

    for (int i = 1; i <= numTerms; i++) {
        rowTerms[a[i].col]++;
    }

    startingPos[0] = 1;
    for (int i = 1; i < numCols; i++) {
        startingPos[i] = startingPos[i - 1] + rowTerms[i - 1];
    }

    for (int i = 1; i <= numTerms; i++) {
        int pos = startingPos[a[i].col]++;
        b[pos].row = a[i].col;
        b[pos].col = a[i].row;
        b[pos].val = a[i].val;
    }

    delete[] rowTerms;
    delete[] startingPos;
}

int main() {
    int rows, cols, numTerms;
    Triplet a[MAX_TERMS], b[MAX_TERMS];

    cout << "Enter number of rows, columns, and non-zero terms: ";
    cin >> rows >> cols >> numTerms;

    a[0].row = rows;
    a[0].col = cols;
    a[0].val = numTerms;

    cout << "Enter (row col value) in row-major order (0-indexed):\n";
    for (int i = 1; i <= numTerms; i++) {
        cin >> a[i].row >> a[i].col >> a[i].val;
    }

    cout << "\nOriginal Triplet Matrix:";
    displayTriplet(a);

    fastTranspose(a, b);
    cout << "\nFast Transposed Triplet Matrix:";
    displayTriplet(b);

    return 0;
}
