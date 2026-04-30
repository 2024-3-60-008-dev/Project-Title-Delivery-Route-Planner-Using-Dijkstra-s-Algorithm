#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

// Adjacency list: pair<neighbor, weight>
typedef pair<int,int> pii;

void dijkstra(int src, int N, vector<vector<pii>>& adj,
              vector<int>& dist, vector<int>& parent) {
    dist.assign(N + 1, INT_MAX);
    parent.assign(N + 1, -1);
    dist[src] = 0;

    // Min-heap: (distance, node)
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();

        if (d > dist[u]) continue; // Outdated entry

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
}

// Reconstruct path from src to dest using parent array
vector<int> getPath(int dest, vector<int>& parent) {
    vector<int> path;
    for (int v = dest; v != -1; v = parent[v])
        path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, E;
    cout << "Enter number of customers (N) and roads (E): ";
    cin >> N >> E;

    // Nodes: 0 (warehouse) to N (customers)
    vector<vector<pii>> adj(N + 1);

    cout << "Enter each road as: u v weight\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); // Undirected graph
    }

    vector<int> dist, parent;
    dijkstra(0, N, adj, dist, parent);

    cout << "\n--- Delivery Routes from Warehouse (Node 0) ---\n\n";
    for (int i = 1; i <= N; i++) {
        cout << "Customer " << i << ": ";
        if (dist[i] == INT_MAX) {
            cout << "Not reachable\n";
        } else {
            cout << "Minimum Distance = " << dist[i] << ", Path = ";
            vector<int> path = getPath(i, parent);
            for (int j = 0; j < (int)path.size(); j++) {
                if (j > 0) cout << " -> ";
                cout << path[j];
            }
            cout << "\n";
        }
    }

    return 0;
}
