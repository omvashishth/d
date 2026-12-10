#include <iostream>
#include <vector>
#include <queue>
#include <utility>
using namespace std;

struct Edge {
    int to;
    int weight;
};

void printPath(const vector<int>& parent, int node) {
    if (node == -1) return;
    if (parent[node] != -1) {
        printPath(parent, parent[node]);
        cout << " -> ";
    }
    cout << node;
}

int main() {
    int v, e, isDirected;
    cout << "Enter number of vertices (0-indexed): ";
    cin >> v;
    cout << "Enter number of edges: ";
    cin >> e;
    cout << "Is the graph directed? (1 = Yes, 0 = No): ";
    cin >> isDirected;

    vector<vector<Edge>> adj(v);
    cout << "Enter " << e << " edges (u v weight, non-negative weight):\n";
    for (int i = 0; i < e; i++) {
        int u, w, wt;
        cin >> u >> w >> wt;
        if (u >= 0 && u < v && w >= 0 && w < v && wt >= 0) {
            adj[u].push_back({w, wt});
            if (!isDirected) adj[w].push_back({u, wt});
        }
    }

    int src, dest;
    cout << "Enter source and destination vertices: ";
    cin >> src >> dest;
    if (src < 0 || src >= v || dest < 0 || dest >= v) {
        cout << "Invalid source or destination vertex!\n";
        return 0;
    }

    const int INF = 1e9;
    vector<int> dist(v, INF);
    vector<int> parent(v, -1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;

        for (size_t i = 0; i < adj[u].size(); i++) {
            int nextV = adj[u][i].to;
            int wt = adj[u][i].weight;
            if (dist[u] + wt < dist[nextV]) {
                dist[nextV] = dist[u] + wt;
                parent[nextV] = u;
                pq.push({dist[nextV], nextV});
            }
        }
    }

    if (dist[dest] == INF) {
        cout << "\nNo path exists from " << src << " to " << dest << ".\n";
    } else {
        cout << "\nShortest Distance from " << src << " to " << dest << " = " << dist[dest] << "\n";
        cout << "Shortest Path: ";
        printPath(parent, dest);
        cout << "\n";
    }

    return 0;
}
