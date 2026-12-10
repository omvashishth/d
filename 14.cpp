#include <iostream>
#include <string>
using namespace std;

int main() {
    string expr;
    int st[50], top = -1;
    cout << "Enter postfix expression: ";
    cin >> expr;

    for (int i = 0; i < (int)expr.length(); i++) {
        char ch = expr[i];
        if (ch >= '0' && ch <= '9') {
            st[++top] = ch - '0';
        } else {
            int b = st[top--];
            int a = st[top--];
            if (ch == '+') st[++top] = a + b;
            else if (ch == '-') st[++top] = a - b;
            else if (ch == '*') st[++top] = a * b;
            else if (ch == '/') {
                if (b == 0) { cout << "Division by zero\n"; return 0; }
                st[++top] = a / b;
            }
        }
    }

    cout << "Result = " << st[top] << "\n";
    return 0;
}
