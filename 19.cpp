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

int findMin(Node* root) {
    while (root->left) root = root->left;
    return root->data;
}

int findMax(Node* root) {
    while (root->right) root = root->right;
    return root->data;
}

int main() {
    Node* root = NULL;
    int n, val;
    cout << "Enter number of nodes: ";
    cin >> n;
    for (int i = 0; i < n; i++) { cin >> val; root = insert(root, val); }

    if (root) {
        cout << "Minimum = " << findMin(root) << "\n";
        cout << "Maximum = " << findMax(root) << "\n";
    }
    return 0;
}
