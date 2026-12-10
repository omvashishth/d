#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
};

Node* newNode(int val) {
    Node* n = new Node;
    n->data = val;
    n->left = NULL;
    n->right = NULL;
    return n;
}

Node* insert(Node* root, int val) {
    if (root == NULL) return newNode(val);
    if (val < root->data) root->left = insert(root->left, val);
    else if (val > root->data) root->right = insert(root->right, val);
    return root;
}

void levelDisplay(Node* root) {
    if (root == NULL) return;
    Node* q[100];
    int front = 0, rear = 0;
    q[rear] = root;
    rear++;

    while (front < rear) {
        int sz = rear - front;
        for (int i = 0; i < sz; i++) {
            Node* c = q[front];
            front++;
            cout << c->data << " ";
            if (c->left != NULL) {
                q[rear] = c->left;
                rear++;
            }
            if (c->right != NULL) {
                q[rear] = c->right;
                rear++;
            }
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
            for (int i = 0; i < n; i++) {
                cin >> val;
                root = insert(root, val);
            }
        } else if (ch == 2) {
            cout << "Enter value: ";
            cin >> val;
            root = insert(root, val);
        } else if (ch == 3) {
            levelDisplay(root);
        }
    } while (ch != 0);
    return 0;
}
