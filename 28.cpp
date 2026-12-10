#include <iostream>
using namespace std;

struct Node {
    int v, w;
    Node* next;
};

Node* adj[20];

void addEdge(int u, int v, int w, int dir) {
    adj[u] = new Node{v, w, adj[u]};
    if (!dir) adj[v] = new Node{u, w, adj[v]};
}

int main() {
    int V, E, u, v, w, src, dest, dir;
    cout << "Enter vertices and edges: ";
    cin >> V >> E;
    cout << "Directed graph? (1=Yes, 0=No): ";
    cin >> dir;
    for (int i = 0; i < V; i++) adj[i] = NULL;
    for (int i = 0; i < E; i++) {
        cin >> u >> v >> w;
        addEdge(u, v, w, dir);
    }

    cout << "Enter source and destination: ";
    cin >> src >> dest;

    int dist[20], vis[20];
    for (int i = 0; i < V; i++) { dist[i] = 999999; vis[i] = 0; }
    dist[src] = 0;

    for (int count = 0; count < V; count++) {
        int minU = -1;
        for (int i = 0; i < V; i++) {
            if (!vis[i] && (minU == -1 || dist[i] < dist[minU])) minU = i;
        }
        if (minU == -1 || dist[minU] == 999999) break;
        vis[minU] = 1;

        for (Node* p = adj[minU]; p; p = p->next) {
            if (dist[minU] + p->w < dist[p->v]) {
                dist[p->v] = dist[minU] + p->w;
            }
        }
    }

    if (dist[dest] == 999999) cout << "No path exists.\n";
    else cout << "Shortest distance from " << src << " to " << dest << " = " << dist[dest] << "\n";
    return 0;
}
