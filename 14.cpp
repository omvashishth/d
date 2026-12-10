#include <iostream>
#include <stack>
#include <string>
#include <cctype>
#include <cmath>
using namespace std;

int evaluatePostfix(const string& expr) {
    stack<int> st;

    for (size_t i = 0; i < expr.length(); i++) {
        char ch = expr[i];
        if (ch == ' ') continue;

        if (isdigit(static_cast<unsigned char>(ch))) {
            st.push(ch - '0');
        } else {
            if (st.size() < 2) {
                cout << "Invalid postfix expression!\n";
                return 0;
            }
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();

            switch (ch) {
                case '+': st.push(a + b); break;
                case '-': st.push(a - b); break;
                case '*': st.push(a * b); break;
                case '/':
                    if (b == 0) {
                        cout << "Error: Division by zero!\n";
                        return 0;
                    }
                    st.push(a / b);
                    break;
                case '^':
                    st.push(static_cast<int>(pow(a, b)));
                    break;
                default:
                    cout << "Unsupported operator: " << ch << "\n";
                    return 0;
            }
        }
    }

    if (st.size() != 1) {
        cout << "Invalid postfix expression!\n";
        return 0;
    }
    return st.top();
}

int main() {
    string expr;
    cout << "Enter single-digit postfix expression (e.g., 231*+9-): ";
    getline(cin, expr);

    int result = evaluatePostfix(expr);
    cout << "Evaluated Result: " << result << "\n";

    return 0;
}
