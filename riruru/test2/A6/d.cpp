#include <bits/stdc++.h>
using namespace std;

pair<int, int> bfs(int start, int n, const vector<vector<int>>& adj) {
    vector<int> dist(n + 1, -1);
    queue<int> q;

    dist[start] = 0;
    q.push(start);

    int farthest_node = start;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        if (dist[u] > dist[farthest_node]) {
            farthest_node = u;
        }

        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    return {farthest_node, dist[farthest_node]};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // 1. Find one endpoint A of the diameter starting from node 1
    int a = bfs(1, n, adj).first;

    // 2. Find the opposite endpoint B and the diameter length starting from A
    auto [b, diameter] = bfs(a, n, adj);

    cout << diameter << "\n";
    cout << a << " " << b << "\n";

    return 0;
}