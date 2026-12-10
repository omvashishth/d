#include <iostream>
using namespace std;

int strLen(const char s[]) {
    int i = 0;
    while (s[i] != '\0') i++;
    return i;
}

void strCopy(char d[], const char s[]) {
    int i = 0;
    while (s[i] != '\0') {
        d[i] = s[i];
        i++;
    }
    d[i] = '\0';
}

void strRev(char s[]) {
    int i = 0, j = strLen(s) - 1;
    while (i < j) {
        char t = s[i];
        s[i] = s[j];
        s[j] = t;
        i++;
        j--;
    }
}

void strConcat(char d[], const char s[]) {
    int i = strLen(d), j = 0;
    while (s[j] != '\0') {
        d[i++] = s[j++];
    }
    d[i] = '\0';
}

int main() {
    char s1[100], s2[100], temp[200];
    int ch;

    cout << "Enter string: ";
    cin.getline(s1, 100);

    do {
        cout << "\n1.Length 2.Copy 3.Reverse 4.Concat 0.Exit: ";
        cin >> ch;
        cin.ignore();
        if (ch == 1) {
            cout << "Length = " << strLen(s1) << "\n";
        } else if (ch == 2) {
            strCopy(temp, s1);
            cout << "Copied: " << temp << "\n";
        } else if (ch == 3) {
            strCopy(temp, s1);
            strRev(temp);
            cout << "Reversed: " << temp << "\n";
        } else if (ch == 4) {
            cout << "Enter second string: ";
            cin.getline(s2, 100);
            strCopy(temp, s1);
            strConcat(temp, s2);
            cout << "Concatenated: " << temp << "\n";
        }
    } while (ch != 0);

    return 0;
}
