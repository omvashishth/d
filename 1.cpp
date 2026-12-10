#include <iostream>
using namespace std;

int strLen(const char s[]) {
    int i = 0;
    while (s[i] != '\0') {
        i++;
    }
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
    int i = 0;
    int j = strLen(s) - 1;
    while (i < j) {
        char temp = s[i];
        s[i] = s[j];
        s[j] = temp;
        i++;
        j--;
    }
}

void strConcat(char d[], const char s[]) {
    int i = strLen(d);
    int j = 0;
    while (s[j] != '\0') {
        d[i] = s[j];
        i++;
        j++;
    }
    d[i] = '\0';
}

int main() {
    char s1[100], s2[100], res[200];
    cout << "Enter first string: ";
    cin.getline(s1, 100);
    cout << "Enter second string: ";
    cin.getline(s2, 100);

    cout << "Length = " << strLen(s1) << "\n";

    strCopy(res, s1);
    cout << "Copy = " << res << "\n";

    strRev(res);
    cout << "Reverse = " << res << "\n";

    strCopy(res, s1);
    strConcat(res, s2);
    cout << "Concat = " << res << "\n";

    return 0;
}
