#include <iostream>
using namespace std;

struct Node {
    int v, w;
    Node* next;
};

struct Edge {
    int u, v, w;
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

int findParent(int p[], int x) {
    while (p[x] != x) x = p[x];
    return x;
}

void kruskal(int n) {
    Edge edges[400];
    int m = 0;
    for (int u = 0; u < n; u++) {
        for (Node* t = adj[u]; t != NULL; t = t->next) {
            if (u < t->v) {
                edges[m].u = u;
                edges[m].v = t->v;
                edges[m].w = t->w;
                m++;
            }
        }
    }

    for (int i = 0; i < m - 1; i++) {
        for (int j = 0; j < m - i - 1; j++) {
            if (edges[j].w > edges[j + 1].w) {
                Edge tmp = edges[j]; edges[j] = edges[j + 1]; edges[j + 1] = tmp;
            }
        }
    }

    int parent[20];
    for (int i = 0; i < n; i++) parent[i] = i;

    int cost = 0, count = 0;
    cout << "\nKruskal's MST Edges:\n";
    for (int i = 0; i < m && count < n - 1; i++) {
        int pu = findParent(parent, edges[i].u);
        int pv = findParent(parent, edges[i].v);
        if (pu != pv) {
            cout << edges[i].u << " - " << edges[i].v << " (w=" << edges[i].w << ")\n";
            cost += edges[i].w;
            parent[pv] = pu;
            count++;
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
    kruskal(n);
    return 0;
}

// A9 Q3 (Unit VI - Graphs): Implement Kruskal's algorithm for MST of user-defined graph using Adjacency List.
