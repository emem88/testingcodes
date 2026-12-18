#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = 4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<int> u(m), v(m);
    vector<ll> w(m);
    for (int i = 0; i < m; i++) cin >> u[i];
    for (int i = 0; i < m; i++) cin >> v[i];
    for (int i = 0; i < m; i++) cin >> w[i];

    vector<vector<pair<int, ll>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        adj[u[i]].push_back({v[i], w[i]});
    }

    vector<array<ll, 2>> dist(n + 1, {INF, INF});
    using State = tuple<ll, int, int>; // {dist, node, last_parity}
    priority_queue<State, vector<State>, greater<State>> pq;

    dist[1][0] = dist[1][1] = 0;
    pq.push({0, 1, 0});
    pq.push({0, 1, 1});

    while (!pq.empty()) {
        auto [du, x, p] = pq.top();
        pq.pop();
        if (du != dist[x][p]) continue;

        for (auto [y, wt] : adj[x]) {
            int np = wt % 2;
            if (np == p) continue;
            if (du + wt < dist[y][np]) {
                dist[y][np] = du + wt;
                pq.push({dist[y][np], y, np});
            }
        }
    }

    ll ans = min(dist[n][0], dist[n][1]);
    cout << (ans == INF ? -1 : ans) << '\n';
    return 0;
}