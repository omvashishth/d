#include <iostream>
using namespace std;

char st[50];
int top = -1;

int prec(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

void printStack() {
    for (int i = 0; i <= top; i++) cout << st[i];
    if (top == -1) cout << "-";
}

int main() {
    char in[100], post[100];
    int k = 0;
    cout << "Enter infix: ";
    cin >> in;

    cout << "Char\tStack\tPostfix\n";
    for (int i = 0; in[i] != '\0'; i++) {
        char ch = in[i];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9')) {
            post[k++] = ch;
        } else if (ch == '(') {
            st[++top] = ch;
        } else if (ch == ')') {
            while (top != -1 && st[top] != '(') post[k++] = st[top--];
            if (top != -1) top--;
        } else {
            while (top != -1 && st[top] != '(' &&
                   (prec(st[top]) > prec(ch) || (prec(st[top]) == prec(ch) && ch != '^'))) {
                post[k++] = st[top--];
            }
            st[++top] = ch;
        }
        post[k] = '\0';
        cout << ch << "\t"; printStack(); cout << "\t" << post << "\n";
    }

    while (top != -1) {
        post[k++] = st[top--];
        post[k] = '\0';
        cout << "end\t"; printStack(); cout << "\t" << post << "\n";
    }

    cout << "Postfix: " << post << "\n";
    return 0;
}
