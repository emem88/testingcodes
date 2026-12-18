#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = 4e18;

vector<ll> dijkstra(int src, int n, const vector<vector<pair<int, ll>>>& adj) {
    vector<ll> dist(n + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();
        if (du != dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (du + w < dist[v]) {
                dist[v] = du + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t;
    if (!(cin >> n >> m >> s >> t)) return 0;

    vector<vector<pair<int, ll>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
    }

    auto distS = dijkstra(s, n, adj);
    auto distT = dijkstra(t, n, adj);

    ll bestTime = INF;
    int bestNode = -1;
    for (int i = 1; i <= n; i++) {
        if (distS[i] == INF || distT[i] == INF) continue;
        ll meetTime = max(distS[i], distT[i]);
        if (meetTime < bestTime) {
            bestTime = meetTime;
            bestNode = i;
        }
    }

    if (bestNode == -1) cout << -1 << '\n';
    else cout << bestTime << ' ' << bestNode << '\n';
    return 0;
}