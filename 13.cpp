#include <iostream>
using namespace std;

struct CharStack {
    char data[100];
    int top;
};

void initStack(CharStack &s) {
    s.top = -1;
}

int isEmpty(CharStack &s) {
    return s.top == -1;
}

void push(CharStack &s, char ch) {
    if (s.top < 99) {
        s.top++;
        s.data[s.top] = ch;
    }
}

char pop(CharStack &s) {
    if (isEmpty(s)) {
        return '\0';
    }
    char ch = s.data[s.top];
    s.top--;
    return ch;
}

char peek(CharStack &s) {
    if (isEmpty(s)) {
        return '\0';
    }
    return s.data[s.top];
}

int isOperand(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
}

int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

void printStack(CharStack &s) {
    if (isEmpty(s)) {
        cout << "Empty";
        return;
    }
    for (int i = 0; i <= s.top; i++) {
        cout << s.data[i];
    }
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
    char infix[100], postfix[100];
    cout << "Enter infix expression (e.g. a-b*c-d/e+f): ";
    readExpr(infix);

    CharStack s;
    initStack(s);
    int k = 0;

    cout << "\nStep-by-step Conversion:\n";
    cout << "Symbol\tStack\t\tPostfix\n";
    cout << "----------------------------------------\n";

    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];
        if (ch == ' ' || ch == '\t') {
            continue;
        }

        if (isOperand(ch)) {
            postfix[k++] = ch;
        } else if (ch == '(') {
            push(s, ch);
        } else if (ch == ')') {
            while (!isEmpty(s) && peek(s) != '(') {
                postfix[k++] = pop(s);
            }
            if (!isEmpty(s) && peek(s) == '(') {
                pop(s);
            }
        } else {
            while (!isEmpty(s) && peek(s) != '(' &&
                   ((ch != '^' && precedence(peek(s)) >= precedence(ch)) ||
                    (ch == '^' && precedence(peek(s)) > precedence(ch)))) {
                postfix[k++] = pop(s);
            }
            push(s, ch);
        }

        postfix[k] = '\0';
        cout << ch << "\t";
        printStack(s);
        cout << "\t\t" << postfix << endl;
    }

    while (!isEmpty(s)) {
        char op = pop(s);
        if (op != '(') {
            postfix[k++] = op;
        }
        postfix[k] = '\0';
        cout << "POP\t";
        printStack(s);
        cout << "\t\t" << postfix << endl;
    }

    cout << "\nPostfix Expression: " << postfix << endl;
    return 0;
}

// A3 Q2 (Unit III - Stack & Queue): Convert infix expression (e.g. a-b*c-d/e+f) into postfix form using stack step by step.
