#include <iostream>
#include <queue>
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
        else cout << "Duplicate value " << val << " ignored.\n";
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

    void create() {
        int n, val;
        cout << "Enter number of nodes to insert: ";
        cin >> n;
        cout << "Enter " << n << " values:\n";
        for (int i = 0; i < n; i++) {
            cin >> val;
            insert(val);
        }
    }

    void levelwiseDisplay() const {
        if (!root) {
            cout << "BST is empty.\n";
            return;
        }
        queue<Node*> q;
        q.push(root);
        cout << "\nLevel-wise BST Display:\n";
        int level = 0;
        while (!q.empty()) {
            int sz = static_cast<int>(q.size());
            cout << "Level " << level++ << ": ";
            for (int i = 0; i < sz; i++) {
                Node* curr = q.front();
                q.pop();
                cout << curr->data << " ";
                if (curr->left) q.push(curr->left);
                if (curr->right) q.push(curr->right);
            }
            cout << "\n";
        }
    }
};

int main() {
    BST tree;
    int choice, val;

    do {
        cout << "\n--- BST Operations Menu ---\n";
        cout << "1. Create BST\n";
        cout << "2. Insert Node\n";
        cout << "3. Level-wise Display\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: tree.create(); break;
            case 2:
                cout << "Enter value to insert: ";
                cin >> val;
                tree.insert(val);
                break;
            case 3: tree.levelwiseDisplay(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
