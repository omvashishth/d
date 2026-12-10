#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
};

Node* insert(Node* root, int val) {
    if (!root) return new Node{val, NULL, NULL};
    if (val < root->data) root->left = insert(root->left, val);
    else if (val > root->data) root->right = insert(root->right, val);
    return root;
}

void levelDisplay(Node* root) {
    if (!root) return;
    Node* q[100];
    int front = 0, rear = 0;
    q[rear++] = root;
    while (front < rear) {
        int sz = rear - front;
        for (int i = 0; i < sz; i++) {
            Node* c = q[front++];
            cout << c->data << " ";
            if (c->left) q[rear++] = c->left;
            if (c->right) q[rear++] = c->right;
        }
        cout << "\n";
    }
}

int main() {
    Node* root = NULL;
    int n, val, ch;
    do {
        cout << "\n1.Create 2.Insert 3.Levelwise Display 0.Exit: ";
        cin >> ch;
        if (ch == 1) {
            cout << "How many nodes: ";
            cin >> n;
            for (int i = 0; i < n; i++) { cin >> val; root = insert(root, val); }
        } else if (ch == 2) {
            cin >> val;
            root = insert(root, val);
        } else if (ch == 3) {
            levelDisplay(root);
        }
    } while (ch != 0);
    return 0;
}
