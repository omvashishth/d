#include <iostream>
using namespace std;

int main() {
    char expr[100];
    int st[50], top = -1;
    cout << "Enter postfix expression: ";
    cin >> expr;

    for (int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];
        if (ch >= '0' && ch <= '9') {
            top++;
            st[top] = ch - '0';
        } else {
            int b = st[top];
            top--;
            int a = st[top];
            top--;

            int ans = 0;
            if (ch == '+') ans = a + b;
            else if (ch == '-') ans = a - b;
            else if (ch == '*') ans = a * b;
            else if (ch == '/') {
                if (b == 0) {
                    cout << "Division by zero\n";
                    return 0;
                }
                ans = a / b;
            }
            top++;
            st[top] = ans;
        }
    }

    cout << "Result = " << st[top] << "\n";
    return 0;
}
