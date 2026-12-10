#include <iostream>
#include <vector>
#include <queue>
#include <utility>
using namespace std;

struct Edge {
    int to;
    int weight;
};

int main() {
    int v, e;
    cout << "Enter number of vertices (0-indexed): ";
    cin >> v;
    cout << "Enter number of edges: ";
    cin >> e;

    vector<vector<Edge>> adj(v);
    cout << "Enter " << e << " undirected weighted edges (u v weight):\n";
    for (int i = 0; i < e; i++) {
        int u, w, wt;
        cin >> u >> w >> wt;
        if (u >= 0 && u < v && w >= 0 && w < v) {
            adj[u].push_back({w, wt});
            adj[w].push_back({u, wt});
        }
    }

    int start;
    cout << "Enter starting vertex for Prim's MST (0 to " << (v - 1) << "): ";
    cin >> start;

    vector<bool> inMST(v, false);
    vector<int> key(v, 1e9);
    vector<int> parent(v, -1);

    // Min-heap storing {key, vertex}
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    key[start] = 0;
    pq.push({0, start});

    int totalWeight = 0;
    int visitedCount = 0;

    while (!pq.empty()) {
        int u = pq.top().second;
        int k = pq.top().first;
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;
        totalWeight += k;
        visitedCount++;

        for (size_t i = 0; i < adj[u].size(); i++) {
            int nextV = adj[u][i].to;
            int wt = adj[u][i].weight;
            if (!inMST[nextV] && wt < key[nextV]) {
                key[nextV] = wt;
                parent[nextV] = u;
                pq.push({key[nextV], nextV});
            }
        }
    }

    cout << "\n--- Prim's Minimum Spanning Tree ---\n";
    for (int i = 0; i < v; i++) {
        if (parent[i] != -1) {
            cout << parent[i] << " -- " << i << "  (Weight: " << key[i] << ")\n";
        }
    }
    if (visitedCount < v) {
        cout << "Note: Graph is disconnected; MST covers only reachable component.\n";
    }
    cout << "Total MST Weight: " << totalWeight << "\n";

    return 0;
}
