#include <iostream>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

string stackToString(stack<char> s) {
    string res;
    while (!s.empty()) {
        res = s.top() + res;
        s.pop();
    }
    return res.empty() ? "-" : res;
}

string infixToPostfix(const string& infix) {
    stack<char> st;
    string postfix;

    cout << "\nStep\tChar\tStack\t\tPostfix\n";
    cout << "------------------------------------------------\n";

    int step = 1;
    for (size_t i = 0; i < infix.length(); i++) {
        char ch = infix[i];
        if (ch == ' ') continue;

        if (isalnum(static_cast<unsigned char>(ch))) {
            postfix += ch;
        } else if (ch == '(') {
            st.push(ch);
        } else if (ch == ')') {
            while (!st.empty() && st.top() != '(') {
                postfix += st.top();
                st.pop();
            }
            if (!st.empty()) st.pop();
        } else if (isOperator(ch)) {
            while (!st.empty() && st.top() != '(' &&
                   (precedence(st.top()) > precedence(ch) ||
                   (precedence(st.top()) == precedence(ch) && ch != '^'))) {
                postfix += st.top();
                st.pop();
            }
            st.push(ch);
        }

        cout << step++ << "\t" << ch << "\t" << stackToString(st) << "\t\t" << postfix << "\n";
    }

    while (!st.empty()) {
        if (st.top() != '(') postfix += st.top();
        st.pop();
        cout << step++ << "\t(end)\t" << stackToString(st) << "\t\t" << postfix << "\n";
    }

    return postfix;
}

int main() {
    string infix;
    cout << "Enter infix expression (e.g., a-b*c-d/e+f): ";
    getline(cin, infix);

    string postfix = infixToPostfix(infix);
    cout << "\nFinal Postfix Expression: " << postfix << "\n";

    return 0;
}
