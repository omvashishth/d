#include <iostream>
#include <stack>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
};

Node* create() {
    int x;
    cin >> x;
    if (x == -1) return NULL;
    Node* n = new Node{x, NULL, NULL};
    cout << "Left of " << x << " (-1 for NULL): ";
    n->left = create();
    cout << "Right of " << x << " (-1 for NULL): ";
    n->right = create();
    return n;
}

void inorder(Node* root) {
    stack<Node*> st;
    Node* curr = root;
    while (curr || !st.empty()) {
        while (curr) { st.push(curr); curr = curr->left; }
        curr = st.top(); st.pop();
        cout << curr->data << " ";
        curr = curr->right;
    }
    cout << "\n";
}

void preorder(Node* root) {
    if (!root) return;
    stack<Node*> st;
    st.push(root);
    while (!st.empty()) {
        Node* c = st.top(); st.pop();
        cout << c->data << " ";
        if (c->right) st.push(c->right);
        if (c->left) st.push(c->left);
    }
    cout << "\n";
}

int countLeaves(Node* root) {
    if (!root) return 0;
    queue<Node*> q;
    q.push(root);
    int cnt = 0;
    while (!q.empty()) {
        Node* c = q.front(); q.pop();
        if (!c->left && !c->right) cnt++;
        if (c->left) q.push(c->left);
        if (c->right) q.push(c->right);
    }
    return cnt;
}

void mirror(Node* root) {
    if (!root) return;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* c = q.front(); q.pop();
        Node* t = c->left; c->left = c->right; c->right = t;
        if (c->left) q.push(c->left);
        if (c->right) q.push(c->right);
    }
}

int main() {
    cout << "Enter root (-1 for NULL): ";
    Node* root = create();

    cout << "Inorder: "; inorder(root);
    cout << "Preorder: "; preorder(root);
    cout << "Leaf Nodes = " << countLeaves(root) << "\n";
    mirror(root);
    cout << "Inorder after Mirror: "; inorder(root);
    return 0;
}
