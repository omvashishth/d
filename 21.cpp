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

Node* findMinNode(Node* root) {
    Node* curr = root;
    while (curr != NULL && curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

Node* deleteBST(Node* root, int key, int &found) {
    if (root == NULL) {
        return NULL;
    }

    if (key < root->data) {
        root->left = deleteBST(root->left, key, found);
    } else if (key > root->data) {
        root->right = deleteBST(root->right, key, found);
    } else {
        found = 1;
        if (root->left == NULL && root->right == NULL) {
            delete root;
            return NULL;
        } else if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        } else {
            Node* succ = findMinNode(root->right);
            root->data = succ->data;
            int dummy = 0;
            root->right = deleteBST(root->right, succ->data, dummy);
        }
    }
    return root;
}

void inorder(Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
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
        cout << "\n--- BST Delete Operations ---\n";
        cout << "1. Create / Insert Nodes into BST\n";
        cout << "2. Display Inorder\n";
        cout << "3. Delete Node from BST\n";
        cout << "4. Exit\n";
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
                if (root == NULL) {
                    cout << "BST is empty!\n";
                } else {
                    cout << "Inorder Traversal: ";
                    inorder(root);
                    cout << endl;
                }
                break;
            case 3:
                if (root == NULL) {
                    cout << "BST is empty!\n";
                } else {
                    cout << "Enter value to delete: ";
                    cin >> val;
                    int found = 0;
                    root = deleteBST(root, val, found);
                    if (found) {
                        cout << val << " deleted successfully.\n";
                    } else {
                        cout << val << " not found in BST!\n";
                    }
                }
                break;
            case 4:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    freeTree(root);
    return 0;
}

// A5 Q5 (Unit IV - Trees): Create a Binary Search Tree (BST) and perform delete operations.
