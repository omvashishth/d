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
int parent[20];

void addEdge(int u, int v, int w) {
    adj[u] = new Node{v, w, adj[u]};
    adj[v] = new Node{u, w, adj[v]};
}

int findRoot(int x) {
    while (parent[x] != x) x = parent[x];
    return x;
}

int main() {
    int V, E, u, v, w;
    cout << "Enter vertices and edges: ";
    cin >> V >> E;
    for (int i = 0; i < V; i++) { adj[i] = NULL; parent[i] = i; }
    for (int i = 0; i < E; i++) {
        cin >> u >> v >> w;
        addEdge(u, v, w);
    }

    Edge edges[100];
    int m = 0;
    for (int i = 0; i < V; i++) {
        for (Node* p = adj[i]; p; p = p->next) {
            if (i < p->v) edges[m++] = {i, p->v, p->w};
        }
    }

    for (int i = 0; i < m - 1; i++) {
        for (int j = i + 1; j < m; j++) {
            if (edges[j].w < edges[i].w) {
                Edge t = edges[i]; edges[i] = edges[j]; edges[j] = t;
            }
        }
    }

    int total = 0;
    cout << "Kruskal's MST:\n";
    for (int i = 0; i < m; i++) {
        int a = findRoot(edges[i].u);
        int b = findRoot(edges[i].v);
        if (a != b) {
            parent[b] = a;
            cout << edges[i].u << " - " << edges[i].v << " : " << edges[i].w << "\n";
            total += edges[i].w;
        }
    }
    cout << "Total Cost = " << total << "\n";
    return 0;
}
