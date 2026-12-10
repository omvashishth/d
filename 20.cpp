#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
};

Node* create() {
    int x; cin >> x;
    if (x == -1) return NULL;
    Node* n = new Node{x, NULL, NULL};
    cout << "Left of " << x << ": "; n->left = create();
    cout << "Right of " << x << ": "; n->right = create();
    return n;
}

void inorder(Node* root) {
    Node *st[100], *curr = root; int top = -1;
    while (curr || top != -1) {
        while (curr) { st[++top] = curr; curr = curr->left; }
        curr = st[top--]; cout << curr->data << " "; curr = curr->right;
    }
    cout << "\n";
}

void preorder(Node* root) {
    if (!root) return;
    Node* st[100]; int top = -1; st[++top] = root;
    while (top != -1) {
        Node* c = st[top--]; cout << c->data << " ";
        if (c->right) st[++top] = c->right;
        if (c->left) st[++top] = c->left;
    }
    cout << "\n";
}

int countLeaves(Node* root) {
    if (!root) return 0;
    Node* q[100]; int f = 0, r = 0, cnt = 0; q[r++] = root;
    while (f < r) {
        Node* c = q[f++];
        if (!c->left && !c->right) cnt++;
        if (c->left) q[r++] = c->left;
        if (c->right) q[r++] = c->right;
    }
    return cnt;
}

void mirror(Node* root) {
    if (!root) return;
    Node* q[100]; int f = 0, r = 0; q[r++] = root;
    while (f < r) {
        Node* c = q[f++];
        Node* t = c->left; c->left = c->right; c->right = t;
        if (c->left) q[r++] = c->left;
        if (c->right) q[r++] = c->right;
    }
}

int main() {
    cout << "Enter root (-1 for NULL): ";
    Node* root = create();
    cout << "Inorder: "; inorder(root);
    cout << "Preorder: "; preorder(root);
    cout << "Leaves: " << countLeaves(root) << "\n";
    mirror(root);
    cout << "Mirror Inorder: "; inorder(root);
    return 0;
}
