#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, q_cnt;
    cin >> n >> m >> s >> q_cnt;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> dist(n + 1, -1);
    queue<int> bfs_q;

    for (int i = 0; i < s; i++) {
        int src;
        cin >> src;
        if (dist[src] == -1) {
            dist[src] = 0;
            bfs_q.push(src);
        }
    }

    while (!bfs_q.empty()) {
        int u = bfs_q.front();
        bfs_q.pop();

        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                bfs_q.push(v);
            }
        }
    }

    for (int i = 0; i < q_cnt; i++) {
        int dest;
        cin >> dest;
        cout << dist[dest] << (i + 1 < q_cnt ? " " : "");
    }
    cout << "\n";

    return 0;
}