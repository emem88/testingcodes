#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, d;
    if (!(cin >> n >> m >> s >> d)) return 0;

    vector<int> u(m), v(m);
    for (int i = 0; i < m; i++) cin >> u[i];
    for (int i = 0; i < m; i++) cin >> v[i];

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        adj[u[i]].push_back(v[i]);
        adj[v[i]].push_back(u[i]);
    }

    for (int i = 1; i <= n; i++) {
        sort(adj[i].begin(), adj[i].end());
    }

    const int INF = 1e9;
    vector<int> dist(n + 1, INF);
    queue<int> q;

    dist[d] = 0;
    q.push(d);

    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        for (int nxt : adj[cur]) {
            if (dist[nxt] > dist[cur] + 1) {
                dist[nxt] = dist[cur] + 1;
                q.push(nxt);
            }
        }
    }

    if (dist[s] == INF) {
        cout << -1 << '\n';
        return 0;
    }

    cout << dist[s] << '\n';
    int cur = s;
    cout << cur;
    while (cur != d) {
        for (int nxt : adj[cur]) {
            if (dist[nxt] == dist[cur] - 1) {
                cur = nxt;
                cout << ' ' << cur;
                break;
            }
        }
    }
    cout << '\n';

    return 0;
}