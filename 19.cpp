#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

Node* createNode(int val) {
    Node* node = new Node;
    node->data = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

Node* insertBST(Node* root, int val) {
    if (root == NULL) {
        return createNode(val);
    }
    if (val < root->data) {
        root->left = insertBST(root->left, val);
    } else if (val > root->data) {
        root->right = insertBST(root->right, val);
    }
    return root;
}

void inorder(Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

int findMin(Node* root) {
    Node* curr = root;
    while (curr->left != NULL) {
        curr = curr->left;
    }
    return curr->data;
}

int findMax(Node* root) {
    Node* curr = root;
    while (curr->right != NULL) {
        curr = curr->right;
    }
    return curr->data;
}

void freeTree(Node* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    Node* root = NULL;
    int n, val;

    cout << "Enter number of nodes in BST: ";
    cin >> n;

    if (n <= 0) {
        cout << "BST is empty!\n";
        return 0;
    }

    cout << "Enter " << n << " values:\n";
    for (int i = 0; i < n; i++) {
        cin >> val;
        root = insertBST(root, val);
    }

    cout << "\nInorder Traversal (Sorted BST): ";
    inorder(root);
    cout << endl;

    cout << "Minimum value in BST = " << findMin(root) << endl;
    cout << "Maximum value in BST = " << findMax(root) << endl;

    freeTree(root);
    return 0;
}

// A5 Q3 (Unit IV - Trees): Create a Binary Search Tree (BST) and find Minimum and Maximum.
