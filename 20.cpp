#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
};

Node* create() {
    int x;
    cin >> x;
    if (x == -1) return NULL;

    Node* n = new Node;
    n->data = x;
    cout << "Left of " << x << " (-1 for NULL): ";
    n->left = create();
    cout << "Right of " << x << " (-1 for NULL): ";
    n->right = create();
    return n;
}

void inorder(Node* root) {
    Node* st[100];
    int top = -1;
    Node* curr = root;
    while (curr != NULL || top != -1) {
        while (curr != NULL) {
            top++;
            st[top] = curr;
            curr = curr->left;
        }
        curr = st[top];
        top--;
        cout << curr->data << " ";
        curr = curr->right;
    }
    cout << "\n";
}

void preorder(Node* root) {
    if (root == NULL) return;
    Node* st[100];
    int top = -1;
    top++;
    st[top] = root;

    while (top != -1) {
        Node* c = st[top];
        top--;
        cout << c->data << " ";
        if (c->right != NULL) {
            top++;
            st[top] = c->right;
        }
        if (c->left != NULL) {
            top++;
            st[top] = c->left;
        }
    }
    cout << "\n";
}

int countLeaves(Node* root) {
    if (root == NULL) return 0;
    Node* q[100];
    int f = 0, r = 0, cnt = 0;
    q[r] = root;
    r++;

    while (f < r) {
        Node* c = q[f];
        f++;
        if (c->left == NULL && c->right == NULL) cnt++;
        if (c->left != NULL) { q[r] = c->left; r++; }
        if (c->right != NULL) { q[r] = c->right; r++; }
    }
    return cnt;
}

void mirror(Node* root) {
    if (root == NULL) return;
    Node* q[100];
    int f = 0, r = 0;
    q[r] = root;
    r++;

    while (f < r) {
        Node* c = q[f];
        f++;
        Node* t = c->left;
        c->left = c->right;
        c->right = t;
        if (c->left != NULL) { q[r] = c->left; r++; }
        if (c->right != NULL) { q[r] = c->right; r++; }
    }
}

int main() {
    cout << "Enter root (-1 for NULL): ";
    Node* root = create();

    cout << "Inorder: ";
    inorder(root);
    cout << "Preorder: ";
    preorder(root);
    cout << "Leaf Nodes: " << countLeaves(root) << "\n";
    mirror(root);
    cout << "Mirror Inorder: ";
    inorder(root);
    return 0;
}
