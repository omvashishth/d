#include <iostream>
using namespace std;

struct Node {
    int v, w;
    Node* next;
};

Node* adj[20];

void addEdge(int u, int v, int w) {
    Node* n1 = new Node;
    n1->v = v;
    n1->w = w;
    n1->next = adj[u];
    adj[u] = n1;

    Node* n2 = new Node;
    n2->v = u;
    n2->w = w;
    n2->next = adj[v];
    adj[v] = n2;
}

int main() {
    int V, E, u, v, w;
    cout << "Enter vertices and edges: ";
    cin >> V >> E;
    for (int i = 0; i < V; i++) adj[i] = NULL;

    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < E; i++) {
        cin >> u >> v >> w;
        addEdge(u, v, w);
    }

    int key[20], parent[20], vis[20];
    for (int i = 0; i < V; i++) {
        key[i] = 999999;
        parent[i] = -1;
        vis[i] = 0;
    }
    key[0] = 0;

    for (int count = 0; count < V; count++) {
        int minU = -1;
        for (int i = 0; i < V; i++) {
            if (vis[i] == 0 && (minU == -1 || key[i] < key[minU])) {
                minU = i;
            }
        }
        vis[minU] = 1;
        for (Node* p = adj[minU]; p != NULL; p = p->next) {
            if (vis[p->v] == 0 && p->w < key[p->v]) {
                key[p->v] = p->w;
                parent[p->v] = minU;
            }
        }
    }

    int total = 0;
    cout << "Prim's MST:\n";
    for (int i = 1; i < V; i++) {
        if (parent[i] != -1) {
            cout << parent[i] << " - " << i << " : " << key[i] << "\n";
            total += key[i];
        }
    }
    cout << "Total Cost = " << total << "\n";
    return 0;
}
