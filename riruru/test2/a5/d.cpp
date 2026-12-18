#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

pair<vector<int>, vector<int>> bfs(int start, int n, const vector<vector<int>>& adj) {
    vector<int> dist(n + 1, INF), parent(n + 1, -1);
    queue<int> q;
    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dist[v] == INF) {
                dist[v] = dist[u] + 1;
                parent[v] = u;
                q.push(v);
            }
        }
    }
    return {dist, parent};
}

vector<int> build_path(int start, int target, const vector<int>& parent) {
    vector<int> path;
    for (int cur = target; cur != -1; cur = parent[cur]) {
        path.push_back(cur);
        if (cur == start) break;
    }
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, d, k;
    if (!(cin >> n >> m >> s >> d >> k)) return 0;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }

    auto [distSK, parSK] = bfs(s, n, adj);
    auto [distKD, parKD] = bfs(k, n, adj);

    if (distSK[k] == INF || distKD[d] == INF) {
        cout << -1 << '\n';
        return 0;
    }

    vector<int> p1 = build_path(s, k, parSK);
    vector<int> p2 = build_path(k, d, parKD);

    vector<int> full = p1;
    for (int i = 1; i < (int)p2.size(); i++) {
        full.push_back(p2[i]);
    }

    cout << (distSK[k] + distKD[d]) << '\n';
    for (int i = 0; i < (int)full.size(); i++) {
        if (i > 0) cout << ' ';
        cout << full[i];
    }
    cout << '\n';

    return 0;
}