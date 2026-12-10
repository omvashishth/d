#include <iostream>
using namespace std;

const int INF = 999999;

struct Node {
    int v, w;
    Node* next;
};

Node* adj[20];

void addEdge(int u, int v, int w) {
    Node* a = new Node; a->v = v; a->w = w; a->next = adj[u]; adj[u] = a;
    Node* b = new Node; b->v = u; b->w = w; b->next = adj[v]; adj[v] = b;
}

void display(int n) {
    cout << "\nAdjacency List:\n";
    for (int i = 0; i < n; i++) {
        cout << i << " -> ";
        for (Node* t = adj[i]; t != NULL; t = t->next)
            cout << "(" << t->v << "," << t->w << ") ";
        cout << endl;
    }
}

void prim(int n) {
    int key[20], parent[20], vis[20];
    for (int i = 0; i < n; i++) {
        key[i] = INF; parent[i] = -1; vis[i] = 0;
    }
    key[0] = 0;

    for (int k = 0; k < n; k++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!vis[i] && (u == -1 || key[i] < key[u])) u = i;
        if (u == -1 || key[u] == INF) break;
        vis[u] = 1;

        for (Node* t = adj[u]; t != NULL; t = t->next) {
            if (!vis[t->v] && t->w < key[t->v]) {
                key[t->v] = t->w;
                parent[t->v] = u;
            }
        }
    }

    int cost = 0;
    cout << "\nPrim's MST Edges:\n";
    for (int i = 1; i < n; i++) {
        if (parent[i] != -1) {
            cout << parent[i] << " - " << i << " (w=" << key[i] << ")\n";
            cost += key[i];
        }
    }
    cout << "Total Cost = " << cost << endl;
}

int main() {
    int n, e, u, v, w;
    cout << "Enter vertices and edges: ";
    cin >> n >> e;
    for (int i = 0; i < n; i++) adj[i] = NULL;

    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < e; i++) {
        cin >> u >> v >> w;
        addEdge(u, v, w);
    }

    display(n);
    prim(n);
    return 0;
}

// A9 Q2 (Unit VI - Graphs): Implement Prim's algorithm for MST of user-defined graph using Adjacency List.
