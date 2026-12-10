#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

struct QNode {
    Node* treeNode;
    QNode* next;
};

struct Queue {
    QNode* front;
    QNode* rear;
    int count;
};

void initQueue(Queue &q) {
    q.front = NULL;
    q.rear = NULL;
    q.count = 0;
}

void enqueue(Queue &q, Node* t) {
    QNode* node = new QNode;
    node->treeNode = t;
    node->next = NULL;
    if (q.rear == NULL) {
        q.front = node;
        q.rear = node;
    } else {
        q.rear->next = node;
        q.rear = node;
    }
    q.count++;
}

Node* dequeue(Queue &q) {
    if (q.front == NULL) {
        return NULL;
    }
    QNode* temp = q.front;
    Node* t = temp->treeNode;
    q.front = q.front->next;
    if (q.front == NULL) {
        q.rear = NULL;
    }
    delete temp;
    q.count--;
    return t;
}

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
    } else {
        cout << "Duplicate value " << val << " ignored.\n";
    }
    return root;
}

void levelwiseDisplay(Node* root) {
    if (root == NULL) {
        cout << "BST is empty!\n";
        return;
    }
    Queue q;
    initQueue(q);
    enqueue(q, root);

    int level = 0;
    cout << "\nLevelwise Display:\n";
    while (q.count > 0) {
        int levelSize = q.count;
        cout << "Level " << level << ": ";
        for (int i = 0; i < levelSize; i++) {
            Node* curr = dequeue(q);
            cout << curr->data << " ";
            if (curr->left != NULL) {
                enqueue(q, curr->left);
            }
            if (curr->right != NULL) {
                enqueue(q, curr->right);
            }
        }
        cout << endl;
        level++;
    }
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
        cout << "\n--- BST (Create, Insert, Levelwise Display) ---\n";
        cout << "1. Create BST (Insert multiple values)\n";
        cout << "2. Insert Single Node\n";
        cout << "3. Levelwise Display\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
            case 1:
                cout << "How many nodes to insert? ";
                cin >> n;
                cout << "Enter " << n << " values:\n";
                for (int i = 0; i < n; i++) {
                    cin >> val;
                    root = insertBST(root, val);
                }
                break;
            case 2:
                cout << "Enter value to insert: ";
                cin >> val;
                root = insertBST(root, val);
                break;
            case 3:
                levelwiseDisplay(root);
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

// A5 Q1 (Unit IV - Trees): Perform Binary Search Tree (BST) operations: Create, Insert, and Levelwise display.
