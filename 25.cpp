#include <iostream>
using namespace std;

int adj[20][20], v;
bool vis[20];

void bfs(int start) {
    for (int i = 0; i < v; i++) vis[i] = false;
    int q[20], front = 0, rear = 0;
    vis[start] = true;
    q[rear] = start;
    rear++;

    cout << "BFS: ";
    while (front < rear) {
        int u = q[front];
        front++;
        cout << u << " ";
        for (int i = 0; i < v; i++) {
            if (adj[u][i] == 1 && !vis[i]) {
                vis[i] = true;
                q[rear] = i;
                rear++;
            }
        }
    }
    cout << "\n";
}

void dfs(int u) {
    vis[u] = true;
    cout << u << " ";
    for (int i = 0; i < v; i++) {
        if (adj[u][i] == 1 && !vis[i]) {
            dfs(i);
        }
    }
}

int main() {
    int e, u, w, start;
    cout << "Enter vertices and edges: ";
    cin >> v >> e;
    cout << "Enter edges (u v):\n";
    for (int i = 0; i < e; i++) {
        cin >> u >> w;
        adj[u][w] = 1;
        adj[w][u] = 1;
    }

    cout << "Enter start vertex: ";
    cin >> start;
    bfs(start);

    for (int i = 0; i < v; i++) vis[i] = false;
    cout << "DFS: ";
    dfs(start);
    cout << "\n";
    return 0;
}
