#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

class BST {
private:
    Node* root;

    Node* insertRec(Node* node, int val) {
        if (!node) return new Node{val, nullptr, nullptr};
        if (val < node->data) node->left = insertRec(node->left, val);
        else if (val > node->data) node->right = insertRec(node->right, val);
        return node;
    }

    Node* findMinNode(Node* node) const {
        while (node && node->left) node = node->left;
        return node;
    }

    Node* deleteRec(Node* node, int key, bool& deleted) {
        if (!node) return nullptr;

        if (key < node->data) {
            node->left = deleteRec(node->left, key, deleted);
        } else if (key > node->data) {
            node->right = deleteRec(node->right, key, deleted);
        } else {
            deleted = true;
            if (!node->left && !node->right) {
                delete node;
                return nullptr;
            } else if (!node->left) {
                Node* temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                Node* temp = node->left;
                delete node;
                return temp;
            } else {
                Node* succ = findMinNode(node->right);
                node->data = succ->data;
                bool dummy = false;
                node->right = deleteRec(node->right, succ->data, dummy);
            }
        }
        return node;
    }

    void inorderRec(Node* node) const {
        if (!node) return;
        inorderRec(node->left);
        cout << node->data << " ";
        inorderRec(node->right);
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    void insert(int val) { root = insertRec(root, val); }

    void remove(int key) {
        bool deleted = false;
        root = deleteRec(root, key, deleted);
        if (deleted) cout << "Deleted " << key << " from BST.\n";
        else cout << "Key " << key << " not found in BST.\n";
    }

    void display() const {
        cout << "BST (Inorder): ";
        inorderRec(root);
        cout << "\n";
    }
};

int main() {
    BST tree;
    int n, val, choice;

    cout << "Enter number of initial nodes: ";
    cin >> n;
    cout << "Enter " << n << " values:\n";
    for (int i = 0; i < n; i++) {
        cin >> val;
        tree.insert(val);
    }

    do {
        cout << "\n--- BST Delete Menu ---\n";
        cout << "1. Insert Node\n";
        cout << "2. Delete Node\n";
        cout << "3. Display BST (Inorder)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> val;
                tree.insert(val);
                break;
            case 2:
                cout << "Enter value to delete: ";
                cin >> val;
                tree.remove(val);
                tree.display();
                break;
            case 3:
                tree.display();
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
