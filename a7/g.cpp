#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = 4e18;

struct Edge {
    int u, v;
    ll w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<Edge> edges(m);
        for (int i = 0; i < m; i++) {
            cin >> edges[i].u >> edges[i].v >> edges[i].w;
        }

        vector<ll> dist(n + 1, INF);
        dist[1] = 0;

        for (int i = 0; i < n - 1; i++) {
            bool changed = false;
            for (const auto& e : edges) {
                if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) {
                    dist[e.v] = dist[e.u] + e.w;
                    changed = true;
                }
            }
            if (!changed) break;
        }

        cout << dist[n] << '\n';
    }
    return 0;
}