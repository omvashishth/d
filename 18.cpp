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

int countNodes(Node* root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int height(Node* root) {
    if (!root) return 0;
    int l = height(root->left), r = height(root->right);
    return 1 + (l > r ? l : r);
}

void mirror(Node* root) {
    if (!root) return;
    Node* t = root->left;
    root->left = root->right;
    root->right = t;
    mirror(root->left);
    mirror(root->right);
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

int main() {
    Node* root = NULL;
    int n, val;
    cout << "Enter number of nodes: ";
    cin >> n;
    for (int i = 0; i < n; i++) { cin >> val; root = insert(root, val); }

    cout << "Total Nodes = " << countNodes(root) << "\n";
    cout << "Height = " << height(root) << "\n";
    mirror(root);
    cout << "Inorder after Mirror: ";
    inorder(root);
    cout << "\n";
    return 0;
}
