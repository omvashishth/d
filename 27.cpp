#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct AdjNode {
    int to;
    int weight;
};

struct Edge {
    int u, v, weight;
};

class DSU {
private:
    vector<int> parent, rankArr;

public:
    DSU(int n) : parent(n), rankArr(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return false;
        if (rankArr[ra] < rankArr[rb]) swap(ra, rb);
        parent[rb] = ra;
        if (rankArr[ra] == rankArr[rb]) rankArr[ra]++;
        return true;
    }
};

int main() {
    int v, e;
    cout << "Enter number of vertices (0-indexed): ";
    cin >> v;
    cout << "Enter number of edges: ";
    cin >> e;

    vector<vector<AdjNode>> adj(v);
    cout << "Enter " << e << " undirected weighted edges (u v weight):\n";
    for (int i = 0; i < e; i++) {
        int u, w, wt;
        cin >> u >> w >> wt;
        if (u >= 0 && u < v && w >= 0 && w < v) {
            adj[u].push_back({w, wt});
            adj[w].push_back({u, wt});
        }
    }

    // Extract unique edges from adjacency list
    vector<Edge> edges;
    for (int u = 0; u < v; u++) {
        for (size_t i = 0; i < adj[u].size(); i++) {
            int to = adj[u][i].to;
            if (u < to) {
                edges.push_back({u, to, adj[u][i].weight});
            }
        }
    }

    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.weight < b.weight;
    });

    DSU dsu(v);
    int totalWeight = 0;
    cout << "\n--- Kruskal's Minimum Spanning Tree ---\n";
    for (size_t i = 0; i < edges.size(); i++) {
        if (dsu.unite(edges[i].u, edges[i].v)) {
            cout << edges[i].u << " -- " << edges[i].v
                 << "  (Weight: " << edges[i].weight << ")\n";
            totalWeight += edges[i].weight;
        }
    }
    cout << "Total MST Weight: " << totalWeight << "\n";

    return 0;
}
