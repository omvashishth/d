#include <iostream>
using namespace std;

struct IntStack {
    int data[100];
    int top;
};

void initStack(IntStack &s) {
    s.top = -1;
}

int isEmpty(IntStack &s) {
    return s.top == -1;
}

void push(IntStack &s, int val) {
    if (s.top < 99) {
        s.top++;
        s.data[s.top] = val;
    }
}

int pop(IntStack &s) {
    int val = s.data[s.top];
    s.top--;
    return val;
}

void readExpr(char s[]) {
    char ch;
    while (cin.get(ch) && (ch == '\n' || ch == '\r'));
    if (!cin) {
        s[0] = '\0';
        return;
    }
    int i = 0;
    while (ch != '\n' && ch != '\r' && i < 99) {
        s[i++] = ch;
        if (!cin.get(ch)) break;
    }
    s[i] = '\0';
}

int main() {
    char expr[100];
    cout << "Enter postfix expression (single-digit operands, e.g. 231*+9-): ";
    readExpr(expr);

    IntStack s;
    initStack(s);

    for (int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];
        if (ch == ' ' || ch == '\t') {
            continue;
        }

        if (ch >= '0' && ch <= '9') {
            push(s, ch - '0');
        } else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            if (s.top < 1) {
                cout << "Invalid postfix expression!\n";
                return 0;
            }
            int op2 = pop(s);
            int op1 = pop(s);
            int res = 0;

            if (ch == '+') res = op1 + op2;
            else if (ch == '-') res = op1 - op2;
            else if (ch == '*') res = op1 * op2;
            else if (ch == '/') {
                if (op2 == 0) {
                    cout << "Error: Division by zero!\n";
                    return 0;
                }
                res = op1 / op2;
            }
            push(s, res);
        } else {
            cout << "Invalid character '" << ch << "' in expression!\n";
            return 0;
        }
    }

    if (s.top != 0) {
        cout << "Invalid postfix expression!\n";
        return 0;
    }

    cout << "Evaluated Result = " << pop(s) << endl;
    return 0;
}

// A3 Q3 (Unit III - Stack & Queue): Evaluate a postfix (RPN) expression with single-digit operands and binary operators (+, -, *, /) using stack.
