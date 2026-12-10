#include <iostream>
using namespace std;

const int MAX_LEN = 200;

int strLength(const char str[]) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

void strCopy(char dest[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void strReverse(char str[]) {
    int left = 0;
    int right = strLength(str) - 1;
    while (left < right) {
        char temp = str[left];
        str[left] = str[right];
        str[right] = temp;
        left++;
        right--;
    }
}

void strConcat(char dest[], const char src[]) {
    int i = strLength(dest);
    int j = 0;
    while (src[j] != '\0' && i < MAX_LEN - 1) {
        dest[i] = src[j];
        i++;
        j++;
    }
    dest[i] = '\0';
}

int main() {
    char str1[MAX_LEN], str2[MAX_LEN], copyBuf[MAX_LEN];
    int choice;

    cout << "Enter first string: ";
    cin.getline(str1, MAX_LEN);

    do {
        cout << "\n--- String Operations Menu ---\n";
        cout << "1. Length Calculation\n";
        cout << "2. Copy String\n";
        cout << "3. Reverse String\n";
        cout << "4. Concatenate Strings\n";
        cout << "5. Enter New First String\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Length of \"" << str1 << "\" = " << strLength(str1) << "\n";
                break;
            case 2:
                strCopy(copyBuf, str1);
                cout << "Copied string: \"" << copyBuf << "\"\n";
                break;
            case 3:
                strCopy(copyBuf, str1);
                strReverse(copyBuf);
                cout << "Reversed string: \"" << copyBuf << "\"\n";
                break;
            case 4:
                cout << "Enter second string to concatenate: ";
                cin.getline(str2, MAX_LEN);
                strCopy(copyBuf, str1);
                strConcat(copyBuf, str2);
                cout << "Concatenated string: \"" << copyBuf << "\"\n";
                break;
            case 5:
                cout << "Enter new string: ";
                cin.getline(str1, MAX_LEN);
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
