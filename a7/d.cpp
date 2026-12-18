#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = 4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, d;
    if (!(cin >> n >> m >> s >> d)) return 0;

    vector<ll> wt(n + 1);
    for (int i = 1; i <= n; i++) cin >> wt[i];

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }

    vector<ll> dist(n + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    dist[s] = wt[s];
    pq.push({dist[s], s});

    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();
        if (du != dist[u]) continue;
        for (int v : adj[u]) {
            if (du + wt[v] < dist[v]) {
                dist[v] = du + wt[v];
                pq.push({dist[v], v});
            }
        }
    }

    cout << (dist[d] == INF ? -1 : dist[d]) << '\n';
    return 0;
}