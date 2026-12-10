#include <iostream>
#include <stack>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

class BinaryTree {
private:
    Node* root;

    void destroy(Node* node) {
        if (!node) return;
        stack<Node*> st;
        st.push(node);
        while (!st.empty()) {
            Node* curr = st.top();
            st.pop();
            if (curr->left) st.push(curr->left);
            if (curr->right) st.push(curr->right);
            delete curr;
        }
    }

public:
    BinaryTree() : root(nullptr) {}
    ~BinaryTree() { destroy(root); }

    void createTree() {
        int val;
        cout << "Enter root value (-1 for NULL): ";
        cin >> val;
        if (val == -1) return;

        root = new Node{val, nullptr, nullptr};
        queue<Node*> q;
        q.push(root);

        while (!q.empty()) {
            Node* curr = q.front();
            q.pop();

            int lval, rval;
            cout << "Enter left child of " << curr->data << " (-1 for NULL): ";
            cin >> lval;
            if (lval != -1) {
                curr->left = new Node{lval, nullptr, nullptr};
                q.push(curr->left);
            }

            cout << "Enter right child of " << curr->data << " (-1 for NULL): ";
            cin >> rval;
            if (rval != -1) {
                curr->right = new Node{rval, nullptr, nullptr};
                q.push(curr->right);
            }
        }
    }

    // a. Non-recursive Inorder Traversal
    void inorderNonRecursive() const {
        cout << "Non-recursive Inorder: ";
        stack<Node*> st;
        Node* curr = root;
        while (curr != nullptr || !st.empty()) {
            while (curr != nullptr) {
                st.push(curr);
                curr = curr->left;
            }
            curr = st.top();
            st.pop();
            cout << curr->data << " ";
            curr = curr->right;
        }
        cout << "\n";
    }

    // b. Non-recursive Preorder Traversal
    void preorderNonRecursive() const {
        cout << "Non-recursive Preorder: ";
        if (!root) {
            cout << "\n";
            return;
        }
        stack<Node*> st;
        st.push(root);
        while (!st.empty()) {
            Node* curr = st.top();
            st.pop();
            cout << curr->data << " ";
            if (curr->right) st.push(curr->right);
            if (curr->left) st.push(curr->left);
        }
        cout << "\n";
    }

    // c. Non-recursive Display Number of Leaf Nodes
    void countLeafNodesNonRecursive() const {
        if (!root) {
            cout << "Number of Leaf Nodes: 0\n";
            return;
        }
        int leafCount = 0;
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node* curr = q.front();
            q.pop();
            if (!curr->left && !curr->right) {
                leafCount++;
            }
            if (curr->left) q.push(curr->left);
            if (curr->right) q.push(curr->right);
        }
        cout << "Number of Leaf Nodes: " << leafCount << "\n";
    }

    // d. Non-recursive Mirror Image
    void mirrorNonRecursive() {
        if (!root) {
            cout << "Tree is empty.\n";
            return;
        }
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node* curr = q.front();
            q.pop();
            Node* temp = curr->left;
            curr->left = curr->right;
            curr->right = temp;
            if (curr->left) q.push(curr->left);
            if (curr->right) q.push(curr->right);
        }
        cout << "Tree mirrored non-recursively.\n";
    }
};

int main() {
    BinaryTree bt;
    bt.createTree();

    int choice;
    do {
        cout << "\n--- Binary Tree Non-Recursive Operations ---\n";
        cout << "1. Inorder Traversal\n";
        cout << "2. Preorder Traversal\n";
        cout << "3. Display Number of Leaf Nodes\n";
        cout << "4. Mirror Image\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: bt.inorderNonRecursive(); break;
            case 2: bt.preorderNonRecursive(); break;
            case 3: bt.countLeafNodesNonRecursive(); break;
            case 4:
                bt.mirrorNonRecursive();
                bt.inorderNonRecursive();
                break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
