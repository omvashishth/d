#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

struct Stack {
    Node* arr[100];
    int top;
};

void initStack(Stack &s) {
    s.top = -1;
}

int isEmpty(Stack &s) {
    return s.top == -1;
}

void push(Stack &s, Node* node) {
    if (s.top < 99) {
        s.top++;
        s.arr[s.top] = node;
    }
}

Node* pop(Stack &s) {
    if (isEmpty(s)) {
        return NULL;
    }
    Node* node = s.arr[s.top];
    s.top--;
    return node;
}

Node* createNode(int val) {
    Node* node = new Node;
    node->data = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void insertBT(Node* &root, int val) {
    Node* newNode = createNode(val);
    if (root == NULL) {
        root = newNode;
        cout << val << " inserted as root.\n";
        return;
    }

    Node* curr = root;
    char dir;
    while (true) {
        cout << "Insert " << val << " to Left (l) or Right (r) of " << curr->data << "? ";
        cin >> dir;
        if (dir == 'l' || dir == 'L') {
            if (curr->left == NULL) {
                curr->left = newNode;
                cout << val << " inserted to left of " << curr->data << ".\n";
                break;
            }
            curr = curr->left;
        } else if (dir == 'r' || dir == 'R') {
            if (curr->right == NULL) {
                curr->right = newNode;
                cout << val << " inserted to right of " << curr->data << ".\n";
                break;
            }
            curr = curr->right;
        } else {
            cout << "Invalid choice! Enter 'l' or 'r'.\n";
        }
    }
}

void nonRecursiveInorder(Node* root) {
    if (root == NULL) {
        cout << "Tree is empty!\n";
        return;
    }
    Stack s;
    initStack(s);
    Node* curr = root;

    cout << "Non-recursive Inorder: ";
    while (curr != NULL || !isEmpty(s)) {
        while (curr != NULL) {
            push(s, curr);
            curr = curr->left;
        }
        curr = pop(s);
        cout << curr->data << " ";
        curr = curr->right;
    }
    cout << endl;
}

void nonRecursivePreorder(Node* root) {
    if (root == NULL) {
        cout << "Tree is empty!\n";
        return;
    }
    Stack s;
    initStack(s);
    push(s, root);

    cout << "Non-recursive Preorder: ";
    while (!isEmpty(s)) {
        Node* curr = pop(s);
        cout << curr->data << " ";
        if (curr->right != NULL) {
            push(s, curr->right);
        }
        if (curr->left != NULL) {
            push(s, curr->left);
        }
    }
    cout << endl;
}

void nonRecursiveLeafCount(Node* root) {
    if (root == NULL) {
        cout << "Number of Leaf Nodes = 0\n";
        return;
    }
    Stack s;
    initStack(s);
    push(s, root);

    int leaves = 0;
    cout << "Leaf nodes: ";
    while (!isEmpty(s)) {
        Node* curr = pop(s);
        if (curr->left == NULL && curr->right == NULL) {
            cout << curr->data << " ";
            leaves++;
        }
        if (curr->right != NULL) {
            push(s, curr->right);
        }
        if (curr->left != NULL) {
            push(s, curr->left);
        }
    }
    cout << "\nTotal Number of Leaf Nodes = " << leaves << endl;
}

void nonRecursiveMirror(Node* root) {
    if (root == NULL) {
        cout << "Tree is empty!\n";
        return;
    }
    Stack s;
    initStack(s);
    push(s, root);

    while (!isEmpty(s)) {
        Node* curr = pop(s);
        Node* temp = curr->left;
        curr->left = curr->right;
        curr->right = temp;

        if (curr->left != NULL) {
            push(s, curr->left);
        }
        if (curr->right != NULL) {
            push(s, curr->right);
        }
    }
    cout << "Mirror image created non-recursively.\n";
    nonRecursiveInorder(root);
}

void freeTree(Node* root) {
    if (root == NULL) return;
    Stack s;
    initStack(s);
    push(s, root);
    while (!isEmpty(s)) {
        Node* curr = pop(s);
        if (curr->left != NULL) push(s, curr->left);
        if (curr->right != NULL) push(s, curr->right);
        delete curr;
    }
}

int main() {
    Node* root = NULL;
    int choice, n, val;

    do {
        cout << "\n--- Binary Tree (Non-recursive Operations) ---\n";
        cout << "1. Create / Insert Nodes\n";
        cout << "2. Non-recursive Inorder Traversal\n";
        cout << "3. Non-recursive Preorder Traversal\n";
        cout << "4. Display Number of Leaf Nodes\n";
        cout << "5. Mirror Image (Non-recursive)\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
            case 1:
                cout << "How many nodes to insert? ";
                cin >> n;
                for (int i = 0; i < n; i++) {
                    cout << "Enter value for node " << (i + 1) << ": ";
                    cin >> val;
                    insertBT(root, val);
                }
                break;
            case 2:
                nonRecursiveInorder(root);
                break;
            case 3:
                nonRecursivePreorder(root);
                break;
            case 4:
                nonRecursiveLeafCount(root);
                break;
            case 5:
                nonRecursiveMirror(root);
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

// A5 Q4 (Unit IV - Trees): Create a Binary Tree and perform non-recursive Inorder, Preorder, Count Leaf Nodes, and Mirror Image.
