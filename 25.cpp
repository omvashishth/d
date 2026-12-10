#include <iostream>
using namespace std;

struct Graph {
    int n;
    int adj[20][20];
};

void bfs(Graph &g, int start) {
    int vis[20] = {0}, q[20], f = 0, r = 0;
    vis[start] = 1;
    q[r++] = start;
    cout << "BFS: ";
    while (f < r) {
        int u = q[f++];
        cout << u << " ";
        for (int v = 0; v < g.n; v++) {
            if (g.adj[u][v] == 1 && !vis[v]) {
                vis[v] = 1;
                q[r++] = v;
            }
        }
    }
    cout << endl;
}

void dfs(Graph &g, int u, int vis[]) {
    vis[u] = 1;
    cout << u << " ";
    for (int v = 0; v < g.n; v++) {
        if (g.adj[u][v] == 1 && !vis[v]) dfs(g, v, vis);
    }
}

int main() {
    Graph g;
    int e, u, v, start;
    cout << "Enter vertices and edges: ";
    cin >> g.n >> e;

    for (int i = 0; i < g.n; i++)
        for (int j = 0; j < g.n; j++)
            g.adj[i][j] = 0;

    cout << "Enter edges (u v):\n";
    for (int i = 0; i < e; i++) {
        cin >> u >> v;
        g.adj[u][v] = 1;
        g.adj[v][u] = 1;
    }

    cout << "\nAdjacency Matrix:\n";
    for (int i = 0; i < g.n; i++) {
        for (int j = 0; j < g.n; j++) cout << g.adj[i][j] << " ";
        cout << endl;
    }

    cout << "Enter start vertex: ";
    cin >> start;
    bfs(g, start);

    int vis[20] = {0};
    cout << "DFS: ";
    dfs(g, start, vis);
    cout << endl;
    return 0;
}

// A9 Q1 (Unit VI - Graphs): Represent user-defined graph with Adjacency Matrix and perform BFS and DFS traversals.
