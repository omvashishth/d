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

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    void insert(int val) {
        root = insertRec(root, val);
    }

    bool findMin(int& outMin) const {
        if (!root) return false;
        Node* curr = root;
        while (curr->left) curr = curr->left;
        outMin = curr->data;
        return true;
    }

    bool findMax(int& outMax) const {
        if (!root) return false;
        Node* curr = root;
        while (curr->right) curr = curr->right;
        outMax = curr->data;
        return true;
    }
};

int main() {
    BST tree;
    int n, val;
    cout << "Enter number of nodes in BST: ";
    cin >> n;
    cout << "Enter " << n << " values:\n";
    for (int i = 0; i < n; i++) {
        cin >> val;
        tree.insert(val);
    }

    int minVal, maxVal;
    if (tree.findMin(minVal) && tree.findMax(maxVal)) {
        cout << "Minimum value in BST: " << minVal << "\n";
        cout << "Maximum value in BST: " << maxVal << "\n";
    } else {
        cout << "BST is empty.\n";
    }

    return 0;
}
