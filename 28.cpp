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

void dijkstra(int n, int src, int dest) {
    int dist[20], vis[20], parent[20];
    for (int i = 0; i < n; i++) {
        dist[i] = INF; vis[i] = 0; parent[i] = -1;
    }
    dist[src] = 0;

    for (int k = 0; k < n; k++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!vis[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1 || dist[u] == INF) break;
        vis[u] = 1;

        for (Node* t = adj[u]; t != NULL; t = t->next) {
            if (!vis[t->v] && dist[u] + t->w < dist[t->v]) {
                dist[t->v] = dist[u] + t->w;
                parent[t->v] = u;
            }
        }
    }

    if (dist[dest] == INF) {
        cout << "No path exists!\n";
        return;
    }

    cout << "\nShortest Distance (" << src << " to " << dest << ") = " << dist[dest] << endl;
    int path[20], len = 0;
    for (int cur = dest; cur != -1; cur = parent[cur]) path[len++] = cur;
    cout << "Path: ";
    for (int i = len - 1; i >= 0; i--) {
        cout << path[i];
        if (i > 0) cout << " -> ";
    }
    cout << endl;
}

int main() {
    int n, e, u, v, w, src, dest;
    cout << "Enter vertices and edges: ";
    cin >> n >> e;
    for (int i = 0; i < n; i++) adj[i] = NULL;

    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < e; i++) {
        cin >> u >> v >> w;
        addEdge(u, v, w);
    }

    display(n);
    cout << "Enter source and destination: ";
    cin >> src >> dest;
    dijkstra(n, src, dest);
    return 0;
}

// A9 Q4 (Unit VI - Graphs): Implement Dijkstra's algorithm for shortest distance between two nodes using Adjacency List.
