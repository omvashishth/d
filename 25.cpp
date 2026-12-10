#include <iostream>
#include <queue>
using namespace std;

const int MAX_V = 20;

void bfs(int adj[MAX_V][MAX_V], int v, int start) {
    bool visited[MAX_V] = {false};
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS Traversal: ";
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        cout << curr << " ";

        for (int i = 0; i < v; i++) {
            if (adj[curr][i] != 0 && !visited[i]) {
                visited[i] = true;
                q.push(i);
            }
        }
    }
    cout << "\n";
}

void dfsRec(int adj[MAX_V][MAX_V], int v, int curr, bool visited[]) {
    visited[curr] = true;
    cout << curr << " ";
    for (int i = 0; i < v; i++) {
        if (adj[curr][i] != 0 && !visited[i]) {
            dfsRec(adj, v, i, visited);
        }
    }
}

void dfs(int adj[MAX_V][MAX_V], int v, int start) {
    bool visited[MAX_V] = {false};
    cout << "DFS Traversal: ";
    dfsRec(adj, v, start, visited);
    cout << "\n";
}

int main() {
    int v, e, isDirected;
    int adj[MAX_V][MAX_V] = {0};

    cout << "Enter number of vertices (max 20, 0-indexed): ";
    cin >> v;
    cout << "Enter number of edges: ";
    cin >> e;
    cout << "Is the graph directed? (1 = Yes, 0 = No): ";
    cin >> isDirected;

    cout << "Enter " << e << " edges (u v):\n";
    for (int i = 0; i < e; i++) {
        int u, w;
        cin >> u >> w;
        if (u >= 0 && u < v && w >= 0 && w < v) {
            adj[u][w] = 1;
            if (!isDirected) adj[w][u] = 1;
        }
    }

    cout << "\nAdjacency Matrix:\n";
    for (int i = 0; i < v; i++) {
        for (int j = 0; j < v; j++) {
            cout << adj[i][j] << " ";
        }
        cout << "\n";
    }

    int start;
    cout << "\nEnter starting vertex (0 to " << (v - 1) << "): ";
    cin >> start;

    if (start >= 0 && start < v) {
        bfs(adj, v, start);
        dfs(adj, v, start);
    } else {
        cout << "Invalid starting vertex!\n";
    }

    return 0;
}
