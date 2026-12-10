#include <iostream>
using namespace std;

void readStr(char s[]) {
    char ch;
    while (cin.get(ch) && (ch == '\n' || ch == '\r'));
    if (!cin) {
        s[0] = '\0';
        return;
    }
    int i = 0;
    while (ch != '\n' && ch != '\r' && i < 99) {
        s[i] = ch;
        i++;
        if (!cin.get(ch)) {
            break;
        }
    }
    s[i] = '\0';
}

int strLength(char s[]) {
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

void strCopy(char dest[], char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void strReverse(char s[]) {
    int i = 0;
    int j = strLength(s) - 1;
    while (i < j) {
        char temp = s[i];
        s[i] = s[j];
        s[j] = temp;
        i++;
        j--;
    }
}

void strConcat(char s1[], char s2[], char res[]) {
    int i = 0;
    while (s1[i] != '\0') {
        res[i] = s1[i];
        i++;
    }
    int j = 0;
    while (s2[j] != '\0' && i < 199) {
        res[i] = s2[j];
        i++;
        j++;
    }
    res[i] = '\0';
}

int main() {
    char s1[100], s2[100], res[200];
    int choice;

    do {
        cout << "\n--- String Operations Menu ---\n";
        cout << "1. Length Calculation\n";
        cout << "2. Copy String\n";
        cout << "3. Reverse String\n";
        cout << "4. Concatenate Strings\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
            case 1:
                cout << "Enter string: ";
                readStr(s1);
                cout << "Length = " << strLength(s1) << endl;
                break;

            case 2:
                cout << "Enter source string: ";
                readStr(s1);
                strCopy(s2, s1);
                cout << "Copied string = " << s2 << endl;
                break;

            case 3:
                cout << "Enter string: ";
                readStr(s1);
                strReverse(s1);
                cout << "Reversed string = " << s1 << endl;
                break;

            case 4:
                cout << "Enter first string: ";
                readStr(s1);
                cout << "Enter second string: ";
                readStr(s2);
                strConcat(s1, s2, res);
                cout << "Concatenated string = " << res << endl;
                break;

            case 5:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}

// A1 Q1 (Unit I - Arrays): Implement basic string operations (length, copy, reverse, concatenation) using 1D char arrays without built-in string functions.
