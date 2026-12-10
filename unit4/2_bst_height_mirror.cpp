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

    int countNodesRec(Node* node) const {
        if (!node) return 0;
        return 1 + countNodesRec(node->left) + countNodesRec(node->right);
    }

    int heightRec(Node* node) const {
        if (!node) return 0;
        int lh = heightRec(node->left);
        int rh = heightRec(node->right);
        return 1 + (lh > rh ? lh : rh);
    }

    void mirrorRec(Node* node) {
        if (!node) return;
        Node* temp = node->left;
        node->left = node->right;
        node->right = temp;
        mirrorRec(node->left);
        mirrorRec(node->right);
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
    int countNodes() const { return countNodesRec(root); }
    int height() const { return heightRec(root); }

    void mirror() {
        mirrorRec(root);
        cout << "Tree mirrored.\n";
    }

    void displayInorder() const {
        cout << "Inorder: ";
        inorderRec(root);
        cout << "\n";
    }
};

int main() {
    BST tree;
    int choice, n, val;

    cout << "Enter initial number of nodes in BST: ";
    cin >> n;
    cout << "Enter " << n << " values:\n";
    for (int i = 0; i < n; i++) {
        cin >> val;
        tree.insert(val);
    }

    do {
        cout << "\n--- BST Operations ---\n";
        cout << "1. Insert Node\n";
        cout << "2. Count Total Nodes\n";
        cout << "3. Compute Height\n";
        cout << "4. Mirror Image\n";
        cout << "5. Display Inorder\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                tree.insert(val);
                break;
            case 2:
                cout << "Total Nodes: " << tree.countNodes() << "\n";
                break;
            case 3:
                cout << "Height of BST (in nodes): " << tree.height() << "\n";
                break;
            case 4:
                tree.mirror();
                tree.displayInorder();
                break;
            case 5:
                tree.displayInorder();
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
