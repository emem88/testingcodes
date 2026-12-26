#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;
    long long w;
    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    sort(edges.begin(), edges.end());

    vector<int> parent(n + 1), sz(n + 1, 1);
    for (int i = 1; i <= n; i++) parent[i] = i;

    auto find_set = [&](auto& self, int x) -> int {
        if (parent[x] == x) return x;
        return parent[x] = self(self, parent[x]);
    };

    vector<vector<pair<int, long long>>> adj(n + 1);
    vector<bool> in_mst(m, false);
    long long mst_cost = 0;
    int mst_edges = 0;

    for (int i = 0; i < m; i++) {
        int ru = find_set(find_set, edges[i].u);
        int rv = find_set(find_set, edges[i].v);
        if (ru != rv) {
            if (sz[ru] < sz[rv]) swap(ru, rv);
            parent[rv] = ru;
            sz[ru] += sz[rv];
            mst_cost += edges[i].w;
            mst_edges++;
            in_mst[i] = true;
            adj[edges[i].u].push_back({edges[i].v, edges[i].w});
            adj[edges[i].v].push_back({edges[i].u, edges[i].w});
            if (mst_edges == n - 1) break;
        }
    }

    if (mst_edges != n - 1) {
        cout << -1 << "\n";
        return 0;
    }

    const long long INF = LLONG_MAX;
    long long ans = INF;

    for (int i = 0; i < m; i++) {
        if (in_mst[i]) continue;
        int start = edges[i].u;
        int target = edges[i].v;
        long long add_w = edges[i].w;

        vector<int> par(n + 1, -1);
        vector<long long> par_w(n + 1, 0);
        queue<int> q;
        par[start] = 0;
        q.push(start);

        while (!q.empty() && par[target] == -1) {
            int cur = q.front();
            q.pop();
            for (const auto& nxt : adj[cur]) {
                int to = nxt.first;
                long long w = nxt.second;
                if (par[to] == -1) {
                    par[to] = cur;
                    par_w[to] = w;
                    q.push(to);
                }
            }
        }

        int cur = target;
        while (cur != start && cur > 0) {
            long long cand = mst_cost + add_w - par_w[cur];
            if (cand > mst_cost) {
                ans = min(ans, cand);
            }
            cur = par[cur];
        }
    }

    if (ans == INF) {
        cout << -1 << "\n";
    } else {
        cout << ans << "\n";
    }

    return 0;
}