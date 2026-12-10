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

int countNodes(Node* root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int computeHeight(Node* root) {
    if (root == NULL) {
        return 0;
    }
    int lh = computeHeight(root->left);
    int rh = computeHeight(root->right);
    return (lh > rh ? lh : rh) + 1;
}

void mirrorTree(Node* root) {
    if (root == NULL) {
        return;
    }
    Node* temp = root->left;
    root->left = root->right;
    root->right = temp;
    mirrorTree(root->left);
    mirrorTree(root->right);
}

void freeTree(Node* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    Node* root = NULL;
    int choice, n, val;

    do {
        cout << "\n--- BST Operations (Count, Height, Mirror) ---\n";
        cout << "1. Insert Nodes into BST\n";
        cout << "2. Display Inorder\n";
        cout << "3. Count Total Nodes\n";
        cout << "4. Compute Height of BST\n";
        cout << "5. Mirror Image of BST\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
            case 1:
                cout << "How many nodes to insert? ";
                cin >> n;
                cout << "Enter values:\n";
                for (int i = 0; i < n; i++) {
                    cin >> val;
                    root = insertBST(root, val);
                }
                break;
            case 2:
                cout << "Inorder Traversal: ";
                inorder(root);
                cout << endl;
                break;
            case 3:
                cout << "Total number of nodes = " << countNodes(root) << endl;
                break;
            case 4:
                cout << "Height of BST = " << computeHeight(root) << endl;
                break;
            case 5:
                mirrorTree(root);
                cout << "Mirror image created! Inorder of Mirrored BST: ";
                inorder(root);
                cout << endl;
                break;
            case 6:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 6);

    freeTree(root);
    return 0;
}

// A5 Q2 (Unit IV - Trees): Perform BST operations: Count total nodes, Compute height, and Mirror Image.
